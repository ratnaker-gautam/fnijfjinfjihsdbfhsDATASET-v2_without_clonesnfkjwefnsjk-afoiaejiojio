//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    pid_t child_pid;
    int read_pipefd[2], write_pipefd[2];

    if (pipe(read_pipefd) == -1 || pipe(write_pipefd) == -1)
    {
        perror("pipe");
        exit(1);
    }

    child_pid = fork();

    if (child_pid == 0)
    {
        // Child process
        close(read_pipefd[1]);
        close(write_pipefd[0]);

        dup2(write_pipefd[1], STDOUT_FILENO);
        execvp("./parent", NULL);
    }
    else
    {
        // Parent process
        close(read_pipefd[0]);
        close(write_pipefd[1]);

        int status;
        char buffer[256];
        while (1)
        {
            if (read(read_pipefd[0], buffer, sizeof(buffer)) == 0)
            {
                printf("Parent received EOF\n");
                break;
            }
            else if (read(read_pipefd[0], buffer, sizeof(buffer)) < 0)
            {
                perror("read");
                exit(1);
            }
            printf("Parent received: %s\n", buffer);
        }

        printf("Parent sending EOF\n");
        write(write_pipefd[1], "EOF", sizeof("EOF") - 1);
        close(write_pipefd[1]);
        waitpid(child_pid, &status, 0);
    }

    return 0;
}