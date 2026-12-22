
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <semaphore.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define COUNT 5000

// Message Queue structure
struct message
{
    long type;
    int value;
};

// Shared Memory structure
struct shared_data
{
    sem_t ready;
    sem_t done;
    int numbers[COUNT];
};

// Calculate elapsed time in milliseconds
double get_time(struct timespec start,
                struct timespec end)
{
    return (end.tv_sec - start.tv_sec) * 1000.0 +
           (end.tv_nsec - start.tv_nsec) / 1000000.0;
}

// Benchmark Message Passing
double test_message_passing()
{
    int msgid;
    pid_t pid;
    struct message msg;

    struct timespec start, end;

    msgid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);

    if (msgid == -1)
    {
        perror("Message queue creation failed");
        return -1;
    }

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        msgctl(msgid, IPC_RMID, NULL);
        return -1;
    }

    // Child receives messages
    if (pid == 0)
    {
        long long sum = 0;

        for (int i = 0; i < COUNT; i++)
        {
            if (msgrcv(msgid, &msg, sizeof(int),
                       1, 0) == -1)
            {
                perror("Message receiving failed");
                _exit(1);
            }

            sum += msg.value;
        }

        printf("Message Passing Checksum: %lld\n", sum);
        fflush(stdout);

        _exit(0);
    }

    // Parent sends messages
    clock_gettime(CLOCK_MONOTONIC, &start);

    msg.type = 1;

    for (int i = 0; i < COUNT; i++)
    {
        msg.value = i + 1;

        if (msgsnd(msgid, &msg, sizeof(int), 0) == -1)
        {
            perror("Message sending failed");
            waitpid(pid, NULL, 0);
            msgctl(msgid, IPC_RMID, NULL);
            return -1;
        }
    }

    int status;
    waitpid(pid, &status, 0);

    clock_gettime(CLOCK_MONOTONIC, &end);

    msgctl(msgid, IPC_RMID, NULL);

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
    {
        printf("Message Passing test failed!\n");
        return -1;
    }

    return get_time(start, end);
}

// Benchmark Shared Memory
double test_shared_memory()
{
    struct shared_data *data;
    pid_t pid;

    struct timespec start, end;

    data = mmap(NULL, sizeof(struct shared_data),
                PROT_READ | PROT_WRITE,
                MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (data == MAP_FAILED)
    {
        perror("Shared memory creation failed");
        return -1;
    }

    if (sem_init(&data->ready, 1, 0) == -1 ||
        sem_init(&data->done, 1, 0) == -1)
    {
        perror("Semaphore initialization failed");
        munmap(data, sizeof(struct shared_data));
        return -1;
    }

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        sem_destroy(&data->ready);
        sem_destroy(&data->done);
        munmap(data, sizeof(struct shared_data));
        return -1;
    }

    // Child reads shared memory
    if (pid == 0)
    {
        long long sum = 0;

        if (sem_wait(&data->ready) == -1)
        {
            perror("Semaphore wait failed");
            _exit(1);
        }

        for (int i = 0; i < COUNT; i++)
        {
            sum += data->numbers[i];
        }

        printf("Shared Memory Checksum: %lld\n", sum);
        fflush(stdout);

        sem_post(&data->done);

        _exit(0);
    }

    // Parent writes shared memory
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < COUNT; i++)
    {
        data->numbers[i] = i + 1;
    }

    sem_post(&data->ready);

    if (sem_wait(&data->done) == -1)
    {
        perror("Semaphore wait failed");
        waitpid(pid, NULL, 0);
        return -1;
    }

    int status;
    waitpid(pid, &status, 0);

    clock_gettime(CLOCK_MONOTONIC, &end);

    sem_destroy(&data->ready);
    sem_destroy(&data->done);

    munmap(data, sizeof(struct shared_data));

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
    {
        printf("Shared Memory test failed!\n");
        return -1;
    }

    return get_time(start, end);
}

int main()
{
    double message_time;
    double shared_time;

    printf("\n");
    printf("========================================\n");
    printf("       IPC PERFORMANCE COMPARISON\n");
    printf("========================================\n");

    printf("Total integers transferred: %d\n", COUNT);

    printf("\nTesting Message Passing...\n");

    message_time = test_message_passing();

    printf("\nTesting Shared Memory...\n");

    shared_time = test_shared_memory();

    if (message_time < 0 || shared_time < 0)
    {
        printf("\nPerformance testing failed!\n");
        return 1;
    }

    printf("\n========================================\n");
    printf("          PERFORMANCE RESULTS\n");
    printf("========================================\n");

    printf("Message Passing Time: %.3f ms\n",
           message_time);

    printf("Shared Memory Time: %.3f ms\n",
           shared_time);

    printf("\n========================================\n");

    if (message_time < shared_time)
    {
        printf("Message Passing was faster in this test.\n");
    }
    else if (shared_time < message_time)
    {
        printf("Shared Memory was faster in this test.\n");
    }
    else
    {
        printf("Both methods took approximately equal time.\n");
    }

    printf("========================================\n");

    printf("\nPerformance Comparison Completed!\n");

    return 0;
}
