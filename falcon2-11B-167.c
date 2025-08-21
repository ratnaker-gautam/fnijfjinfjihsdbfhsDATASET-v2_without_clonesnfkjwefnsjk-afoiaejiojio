//Falcon2-11B DATASET v1.0 Category: Basic Unix-like Shell ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1000
#define MAX_PROCESSES 10

int main(int argc, char *argv[])
{
    pid_t pid;
    int status;
    int fd[2];
    char buf[MAX_LINE_LENGTH];

    if(pipe(fd) == -1)
    {
        perror("pipe");
        exit(1);
    }

    if(argc < 2)
    {
        printf("Usage: %s command [arg1...]\n", argv[0]);
        exit(1);
    }

    pid = fork();
    if(pid == -1)
    {
        perror("fork");
        exit(1);
    }
    else if(pid == 0)
    {
        // Child process
        close(fd[1]);
        dup2(fd[0], STDOUT_FILENO);
        dup2(fd[0], STDIN_FILENO);
        execvp(argv[1], argv+1);
        exit(1);
    }
    else
    {
        // Parent process
        close(fd[0]);
        if(waitpid(pid, &status, 0) == -1)
        {
            perror("waitpid");
            exit(1);
        }
        if(WIFEXITED(status))
        {
            printf("Exit code: %d\n", WEXITSTATUS(status));
        }
        else if(WIFSIGNALED(status))
        {
            printf("Signal: %d\n", WTERMSIG(status));
        }
        else
        {
            printf("Unknown status\n");
        }
        if(close(fd[1]) == -1)
        {
            perror("close");
            exit(1);
        }
        dup2(STDIN_FILENO, fd[1]);
        execvp(argv[1], argv+1);
        exit(1);
    }

    return 0;
}