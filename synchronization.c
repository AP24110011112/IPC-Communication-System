
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <semaphore.h>

struct shared_data {
    int value;
    sem_t semaphore;
};

int main()
{
    struct shared_data *data;

    // Create shared memory mapping
    data = mmap(NULL, sizeof(struct shared_data),
                PROT_READ | PROT_WRITE,
                MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (data == MAP_FAILED) {
        perror("mmap failed");
        return 1;
    }

    // Initialize process-shared semaphore
    if (sem_init(&data->semaphore, 1, 0) == -1) {
        perror("Semaphore initialization failed");
        munmap(data, sizeof(struct shared_data));
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        sem_destroy(&data->semaphore);
        munmap(data, sizeof(struct shared_data));
        return 1;
    }

    if (pid == 0) {

        // Child waits for parent's signal
        printf("Child: Waiting for semaphore signal...\n");

        sem_wait(&data->semaphore);

        printf("Child: Reading shared data...\n");
        printf("Received value: %d\n", data->value);

    }
    else {

        // Parent writes data
        printf("Parent: Writing data...\n");

        data->value = 100;

        printf("Parent: Data written successfully!\n");

        // Signal the child
        sem_post(&data->semaphore);

        printf("Parent: Semaphore signal sent!\n");

        wait(NULL);

        sem_destroy(&data->semaphore);

        munmap(data, sizeof(struct shared_data));

        printf("Synchronization completed!\n");
    }

    return 0;
}
