//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    pid_t child_pid;
    int pipefd[2];
    char buffer[256];
    int num;

    // Create a pipe for communication
    if (pipe(pipefd) == -1)
    {
        fprintf(stderr, "pipe failed\n");
        exit(1);
    }

    // Fork a child process
    if ((child_pid = fork()) == 0)
    {
        // Child process
        while (1)
        {
            // Read from pipe
            read(pipefd[0], buffer, sizeof(buffer));

            // Process the input
            num = atoi(buffer);
            printf("Received number: %d\n", num);

            // Send back the number plus 1
            sprintf(buffer, "%d", num + 1);
            write(pipefd[1], buffer, sizeof(buffer));
        }
    }
    else
    {
        // Parent process
        while (1)
        {
            // Send number to child
            sprintf(buffer, "%d", rand() % 10);
            write(pipefd[1], buffer, sizeof(buffer));

            // Read response from child
            read(pipefd[0], buffer, sizeof(buffer));

            // Print response
            printf("Received response: %s\n", buffer);
        }
    }

    close(pipefd[0]);
    close(pipefd[1]);

    return 0;
}