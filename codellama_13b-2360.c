//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define BUFFER_SIZE 1024

// Struct to hold message
typedef struct {
    long mtype;
    char mtext[BUFFER_SIZE];
} message;

int main() {
    // Create a message queue
    int msqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Parent process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        // Create a message
        message msg;
        msg.mtype = 1;
        strcpy(msg.mtext, "Hello, world!");

        // Send message
        if (msgsnd(msqid, &msg, sizeof(msg), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        printf("Child process sent message\n");
    } else {
        // Parent process
        // Wait for message
        message msg;
        if (msgrcv(msqid, &msg, sizeof(msg), 1, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        printf("Parent process received message: %s\n", msg.mtext);
    }

    return 0;
}