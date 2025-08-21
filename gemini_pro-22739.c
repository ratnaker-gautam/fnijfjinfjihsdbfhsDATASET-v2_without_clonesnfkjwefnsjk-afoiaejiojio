//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: satisfied
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>
#include <string.h>

// Define the message structure
typedef struct {
    long msgtype;
    char mtext[128];
} message_t;

// Declare the message queue ID
int msqid;

// Initialize the message queue
void init_msgqueue() {
    // Get the message queue ID
    msqid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }
}

// Send a message
void send_message(char *message, long type) {
    // Create a message
    message_t msg;
    msg.msgtype = type;
    strcpy(msg.mtext, message);

    // Send the message
    if (msgsnd(msqid, &msg, sizeof(message_t), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
}

// Receive a message
void receive_message(long type) {
    // Create a message
    message_t msg;
    msg.msgtype = type;

    // Receive the message
    if (msgrcv(msqid, &msg, sizeof(message_t), type, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }

    // Print the message
    printf("Received message: %s\n", msg.mtext);
}

// Delete the message queue
void delete_msgqueue() {
    // Delete the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    // Initialize the message queue
    init_msgqueue();

    // Send a message
    send_message("Hello, world!", 1);

    // Receive a message
    receive_message(1);

    // Delete the message queue
    delete_msgqueue();

    return EXIT_SUCCESS;
}