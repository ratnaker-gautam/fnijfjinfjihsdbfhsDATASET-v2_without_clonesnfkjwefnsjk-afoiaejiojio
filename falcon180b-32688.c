//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_BUF_SIZE 1024

int main()
{
    int fd[2];
    pid_t child_pid;
    char input_buf[MAX_BUF_SIZE];
    char output_buf[MAX_BUF_SIZE];

    if (pipe(fd) == -1)
    {
        printf("Pipe creation failed\n");
        exit(1);
    }

    child_pid = fork();

    if (child_pid == 0)
    {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);

        execlp("ls", "ls", NULL);

        printf("Child process failed to execute\n");
        exit(1);
    }
    else if (child_pid < 0)
    {
        printf("Fork failed\n");
        exit(1);
    }

    close(fd[1]);

    while (fgets(input_buf, MAX_BUF_SIZE, stdin)!= NULL)
    {
        input_buf[strcspn(input_buf, "\n")] = '\0';

        write(fd[0], input_buf, strlen(input_buf));
    }

    close(fd[0]);

    while (read(fd[0], output_buf, MAX_BUF_SIZE)!= 0)
    {
        output_buf[strcspn(output_buf, "\n")] = '\0';

        printf("%s", output_buf);
    }

    close(fd[0]);

    wait(NULL);

    return 0;
}