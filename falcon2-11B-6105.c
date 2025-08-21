//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: artistic
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/stat.h>
#include <fcntl.h>

int main()
{
    pid_t pid;
    int status;
    char buffer[1024];

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }

    if (pid > 0)
    {
        /* Parent process */
        int i;
        printf("Parent process id is %d\n", getpid());
        for (i = 0; i < 10; i++)
        {
            sleep(1);
            printf(".");
            fflush(stdout);
        }
        printf("\n");
        exit(0);
    }

    /* Child process */
    printf("Child process id is %d\n", getpid());
    while (1)
    {
        pid = wait(&status);
        if (WIFEXITED(status))
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        else
            printf("Child process terminated abnormally\n");
    }

    return 0;
}