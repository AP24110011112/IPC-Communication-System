
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int choice;

    while (1)
    {
        printf("\n");
        printf("========================================\n");
        printf("        IPC COMMUNICATION SYSTEM\n");
        printf("========================================\n");

        printf("1. Message Passing\n");
        printf("2. Shared Memory\n");
        printf("3. Semaphore Synchronization\n");
        printf("4. IPC Performance Comparison\n");
        printf("5. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                // Clear invalid input
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                printf("\nStarting Message Passing...\n");

                if (system("./message_queue") != 0)
                {
                    printf("Message Passing execution failed!\n");
                }
                break;

            case 2:
                printf("\nStarting Shared Memory...\n");

                if (system("./shared_memory") != 0)
                {
                    printf("Shared Memory execution failed!\n");
                }
                break;

            case 3:
                printf("\nStarting Semaphore Synchronization...\n");

                if (system("./synchronization") != 0)
                {
                    printf("Semaphore execution failed!\n");
                }
                break;

            case 4:
                printf("\nStarting IPC Performance Comparison...\n");

                if (system("./performance") != 0)
                {
                    printf("Performance testing failed!\n");
                }
                break;

            case 5:
                printf("\n========================================\n");
                printf("Thank you for using IPC Communication System!\n");
                printf("========================================\n");
                return 0;

            default:
                printf("\nInvalid choice! Please select 1 to 5.\n");
        }
    }

    return 0;
}
