//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <time.h>
#include <string.h>

int main()
{
    // Decentralized Interprocess Communication using Message Queues

    // Create a new message queue
    int msgqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);

    // Check if the message queue was created successfully
    if (msgqid == -1)
    {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Fork a new process
    pid_t childpid = fork();

    // Check if the child process was created successfully
    if (childpid == -1)
    {
        printf("Error forking process\n");
        exit(1);
    }

    // If the parent process
    if (childpid > 0)
    {
        // Wait for the child process to finish
        wait(NULL);

        // Send a message to the child process
        int msg = 42;
        msgsnd(msgqid, &msg, sizeof(int), 0);

        // Receive a message from the child process
        int received_msg;
        msgrcv(msgqid, &received_msg, sizeof(int), 0, 0);

        printf("Received message: %d\n", received_msg);
    }
    // If the child process
    else
    {
        // Receive a message from the parent process
        int received_msg;
        msgrcv(msgqid, &received_msg, sizeof(int), 0, 0);

        printf("Received message: %d\n", received_msg);

        // Send a message to the parent process
        int msg = 84;
        msgsnd(msgqid, &msg, sizeof(int), 0);

        // Exit the child process
        exit(0);
    }

    return 0;
}