//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
struct msgbuf {
    long mtype; // Message type
    char mtext[100]; // Message text
};

// Main function
int main() {
    // Create a message queue
    key_t key = ftok("msgq.txt", 'a'); // Generate a unique key
    int msgqid = msgget(key, IPC_CREAT | 0666); // Create the message queue
    if (msgqid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Create a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Child process
    if (child_pid == 0) {
        // Send a message to the message queue
        struct msgbuf msg;
        msg.mtype = 1; // Set the message type
        strcpy(msg.mtext, "Hello from the child process"); // Set the message text
        if (msgsnd(msgqid, &msg, sizeof(msg.mtext), 0) == -1) {
            perror("msgsnd");
            exit(EXIT_FAILURE);
        }

        // Exit the child process
        exit(EXIT_SUCCESS);
    }

    // Parent process
    else {
        // Receive a message from the message queue
        struct msgbuf msg;
        if (msgrcv(msgqid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }

        // Print the received message
        printf("Message received from the child process: %s\n", msg.mtext);

        // Remove the message queue
        if (msgctl(msgqid, IPC_RMID, NULL) == -1) {
            perror("msgctl");
            exit(EXIT_FAILURE);
        }
    }

    return EXIT_SUCCESS;
}