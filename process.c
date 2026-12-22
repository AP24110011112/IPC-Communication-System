
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main()
{
    pid_t pid;

    pid = fork();

    if (pid < 0)
    {
        printf("Process creation failed!\n");
    }
    else if (pid == 0)
    {
        printf("I am the Child Process\n");
        printf("Child PID: %d\n", getpid());
    }
    else
    {
        printf("I am the Parent Process\n");
        printf("Parent PID: %d\n", getpid());
        printf("Child PID: %d\n", pid);
    }

    return 0;
}
