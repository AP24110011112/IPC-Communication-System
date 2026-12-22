
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

#define MAX 10

struct shared_data
{
    int count;
    int numbers[MAX];
};

int main()
{
    int shmid;
    pid_t pid;

    struct shared_data *data;

    // Step 1: Create shared memory
    shmid = shmget(IPC_PRIVATE,
                   sizeof(struct shared_data),
                   IPC_CREAT | 0666);

    if (shmid == -1)
    {
        perror("Shared memory creation failed");
        return 1;
    }

    // Step 2: Attach shared memory
    data = (struct shared_data *)shmat(shmid, NULL, 0);

    if (data == (void *)-1)
    {
        perror("Shared memory attachment failed");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    printf("\n===== SHARED MEMORY =====\n");
    printf("Shared Memory Created Successfully!\n");

    // Step 3: Get input from user
    printf("\nEnter how many numbers (1-10): ");

    if (scanf("%d", &data->count) != 1 ||
        data->count < 1 || data->count > MAX)
    {
        printf("Invalid number of elements!\n");
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    printf("Enter %d numbers:\n", data->count);

    for (int i = 0; i < data->count; i++)
    {
        printf("Number %d: ", i + 1);

        if (scanf("%d", &data->numbers[i]) != 1)
        {
            printf("Invalid input!\n");
            shmdt(data);
            shmctl(shmid, IPC_RMID, NULL);
            return 1;
        }
    }

    // Step 4: Create child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    // Step 5: Child reads shared memory
    if (pid == 0)
    {
        printf("\nChild Process PID: %d\n", getpid());
        printf("Reading data from shared memory...\n");

        printf("\nReceived numbers: ");

        for (int i = 0; i < data->count; i++)
        {
            printf("%d ", data->numbers[i]);
        }

        printf("\nData received successfully!\n");

        shmdt(data);
        exit(0);
    }

    // Step 6: Parent process
    else
    {
        printf("\nParent Process PID: %d\n", getpid());
        printf("Data stored in shared memory successfully!\n");

        wait(NULL);

        // Step 7: Detach and delete shared memory
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);

        printf("\nShared Memory Deleted Successfully!\n");
    }

    return 0;
}
