//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 1024
#define READ_FLAG 1
#define WRITE_FLAG 2

int main()
{
    int fd[2];
    char buffer[MAX_SIZE];
    int nbytes;

    if (pipe(fd) == -1)
    {
        printf("Pipe creation failed\n");
        exit(1);
    }

    printf("Pipe created successfully\n");

    switch (fork())
    {
        case -1:
            printf("Fork failed\n");
            exit(1);
        case 0:
            close(fd[0]);
            printf("Child process writing to pipe\n");
            strcpy(buffer, "Hello from child process\n");
            nbytes = write(fd[1], buffer, strlen(buffer));
            if (nbytes == -1)
            {
                printf("Write failed\n");
                exit(1);
            }
            printf("Child process wrote %d bytes to pipe\n", nbytes);
            break;
        default:
            close(fd[1]);
            printf("Parent process reading from pipe\n");
            nbytes = read(fd[0], buffer, MAX_SIZE);
            if (nbytes == -1)
            {
                printf("Read failed\n");
                exit(1);
            }
            printf("Parent process read %d bytes from pipe\n", nbytes);
            printf("Child process message: %s\n", buffer);
            break;
    }

    return 0;
}