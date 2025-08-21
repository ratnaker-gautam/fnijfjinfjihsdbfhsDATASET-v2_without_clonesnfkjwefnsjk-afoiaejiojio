//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

// Function to create a new pipe
int createPipe(int pipeFD[])
{
    int readFD, writeFD;
    if (pipe(pipeFD) == -1)
        return -1;
    return readFD;
}

// Function to close a pipe
void closePipe(int pipeFD[])
{
    if (pipeFD[0]!= -1)
        close(pipeFD[0]);
    if (pipeFD[1]!= -1)
        close(pipeFD[1]);
}

// Function to fork a child process
pid_t forkProcess()
{
    return fork();
}

// Function to read from the child's pipe
int readFromChild(int pipeFD[])
{
    char message[1024];
    if (read(pipeFD[0], message, sizeof(message)) == -1)
        return -1;
    printf("Child: Received message: %s\n", message);
    return 0;
}

// Function to write to the child's pipe
int writeToChild(int pipeFD[], char *message)
{
    if (write(pipeFD[1], message, strlen(message)) == -1)
        return -1;
    printf("Parent: Sent message: %s\n", message);
    return 0;
}

int main()
{
    int pipeFD[2];
    pid_t childProcessID;
    int status;

    childProcessID = forkProcess();

    if (childProcessID == 0) // Child process
    {
        printf("Child process started\n");
        closePipe(pipeFD);
        readFromChild(pipeFD);
        close(pipeFD[1]);
    }
    else if (childProcessID > 0) // Parent process
    {
        printf("Parent process started\n");
        int pipeFD[2];
        createPipe(pipeFD);
        writeToChild(pipeFD, "Hello, world!");
        close(pipeFD[0]);
        wait(&status);
        close(pipeFD[1]);
    }
    else
    {
        printf("Error: Could not start child process\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}