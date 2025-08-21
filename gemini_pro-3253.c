//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
typedef struct {
    long mtype;
    char mtext[1024];
} message_t;

int main() {
    // Create a message queue
    key_t key = ftok("message_queue_key", 1);
    int msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Create a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // Parent process
    if (pid > 0) {
        // Send a message to the child process
        message_t message;
        message.mtype = 1;
        strcpy(message.mtext, "Hello from parent!");
        if (msgsnd(msqid, &message, sizeof(message), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        // Wait for the child process to finish
        int status;
        wait(&status);

        // Delete the message queue
        msgctl(msqid, IPC_RMID, NULL);
    }

    // Child process
    else {
        // Receive a message from the parent process
        message_t message;
        if (msgrcv(msqid, &message, sizeof(message), 1, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // Print the message
        printf("Received message: %s\n", message.mtext);
    }

    return 0;
}