//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: careful
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

#define MAX_SIZE 100

int main()
{
    char msg[MAX_SIZE];
    int fd[2];
    pid_t pid;

    // Create pipe
    if(pipe(fd) == -1)
    {
        printf("Pipe creation failed\n");
        exit(1);
    }

    // Fork a child process
    pid = fork();

    // Check if process is parent or child
    if(pid == 0)
    {
        // Child process
        close(fd[0]);
        write(fd[1], "Hello from child", strlen("Hello from child"));
        close(fd[1]);
        exit(0);
    }
    else if(pid > 0)
    {
        // Parent process
        close(fd[1]);
        read(fd[0], msg, MAX_SIZE);
        printf("Message from child: %s\n", msg);
        close(fd[0]);
        exit(0);
    }
    else
    {
        // Fork failed
        printf("Fork failed\n");
        exit(1);
    }

    return 0;
}