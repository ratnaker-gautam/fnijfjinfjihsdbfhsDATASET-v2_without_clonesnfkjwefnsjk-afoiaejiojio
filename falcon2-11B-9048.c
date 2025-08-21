//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    int parent_pipe[2];
    int child_pipe[2];

    if (pipe(parent_pipe) == -1 || pipe(child_pipe) == -1)
    {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid = fork();

    if (child_pid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    else if (child_pid == 0)
    {
        close(parent_pipe[0]);

        dup2(child_pipe[1], STDOUT_FILENO);

        char message[] = "Hello, parent process!\n";

        write(child_pipe[1], message, sizeof(message));

        exit(EXIT_SUCCESS);
    }

    close(child_pipe[1]);

    dup2(parent_pipe[0], STDOUT_FILENO);

    char message[1024];

    while (read(parent_pipe[1], message, sizeof(message)) > 0)
    {
        printf("%s\n", message);
    }

    close(parent_pipe[1]);

    exit(EXIT_SUCCESS);
}