
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

struct message
{
    long message_type;
    char message_text[100];
};

int main()
{
    int msgid;
    pid_t pid;
    struct message msg;

    // Step 1: Create message queue
    msgid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);

    if (msgid == -1)
    {
        perror("Message queue creation failed");
        return 1;
    }

    printf("\n===== MESSAGE PASSING =====\n");
    printf("Message Queue Created Successfully!\n");

    // Step 2: Create child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        msgctl(msgid, IPC_RMID, NULL);
        return 1;
    }

    // Step 3: Child Process - Receiver
    if (pid == 0)
    {
        printf("\nChild Process: Waiting for message...\n");

        if (msgrcv(msgid, &msg,
                   sizeof(msg.message_text), 1, 0) == -1)
        {
            perror("Message receiving failed");
            exit(1);
        }

        printf("Child Process Received: %s\n",
               msg.message_text);

        exit(0);
    }

    // Step 4: Parent Process - Sender
    else
    {
        printf("\nParent Process PID: %d\n", getpid());
        printf("Child Process PID: %d\n", pid);

        printf("\nEnter your message: ");
        fflush(stdout);

        if (fgets(msg.message_text,
                  sizeof(msg.message_text), stdin) == NULL)
        {
            fprintf(stderr, "Message input failed!\n");
            msgctl(msgid, IPC_RMID, NULL);
            wait(NULL);
            return 1;
        }

        // Remove newline character
        msg.message_text[
            strcspn(msg.message_text, "\n")
        ] = '\0';

        msg.message_type = 1;

        // Step 5: Send message
        if (msgsnd(msgid, &msg,
                   strlen(msg.message_text) + 1, 0) == -1)
        {
            perror("Message sending failed");
            wait(NULL);
            msgctl(msgid, IPC_RMID, NULL);
            return 1;
        }

        printf("\nMessage Sent Successfully!\n");

        // Wait for child process
        wait(NULL);

        // Step 6: Delete message queue
        msgctl(msgid, IPC_RMID, NULL);

        printf("Message Queue Deleted Successfully!\n");
    }

    return 0;
}
