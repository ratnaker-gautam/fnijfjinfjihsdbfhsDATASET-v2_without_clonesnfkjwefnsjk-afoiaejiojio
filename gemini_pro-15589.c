//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Create a custom data structure for the message queue
typedef struct {
    long mtype; // Message type
    int data; // Message data
} message_t;

// Create a shared memory segment
int main() {
    // Create a message queue
    int msgid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (msgid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Create a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process sends a message to the message queue
    if (pid == 0) {
        message_t msg;
        msg.mtype = 1;
        msg.data = 42;
        if (msgsnd(msgid, &msg, sizeof(msg), 0) == -1) {
            perror("msgsnd");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }

    // Parent process receives the message from the message queue
    else {
        message_t msg;
        if (msgrcv(msgid, &msg, sizeof(msg), 1, 0) == -1) {
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }
        printf("Received message: %d\n", msg.data);
        // Wait for the child process to finish
        wait(NULL);
        // Destroy the message queue
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }

    return 0;
}