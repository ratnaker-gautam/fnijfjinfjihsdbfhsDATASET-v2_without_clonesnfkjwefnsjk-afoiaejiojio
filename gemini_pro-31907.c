//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

// Define the message structure
typedef struct {
    long mtype;
    char mtext[256];
} message_t;

// Define the message queue key
#define MSG_KEY 12345

// Define the message queue permissions
#define MSG_PERMISSIONS 0600

// Create a message queue
int create_message_queue() {
    int msgqid;

    // Create the message queue
    if ((msgqid = msgget(MSG_KEY, MSG_PERMISSIONS | IPC_CREAT)) == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    return msgqid;
}

// Send a message to a message queue
void send_message(int msgqid, long mtype, char *mtext) {
    message_t message;

    // Set the message type
    message.mtype = mtype;

    // Set the message text
    strcpy(message.mtext, mtext);

    // Send the message
    if (msgsnd(msgqid, &message, sizeof(message_t) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
}

// Receive a message from a message queue
void receive_message(int msgqid, long mtype, char *mtext) {
    message_t message;

    // Receive the message
    if (msgrcv(msgqid, &message, sizeof(message_t) - sizeof(long), mtype, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }

    // Copy the message text to the provided buffer
    strcpy(mtext, message.mtext);
}

// Delete a message queue
void delete_message_queue(int msgqid) {
    // Delete the message queue
    if (msgctl(msgqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main(int argc, char *argv[]) {
    int msgqid;
    char mtext[256];

    // Create the message queue
    msgqid = create_message_queue();

    // Send a message to the message queue
    send_message(msgqid, 1, "Hello, world!");

    // Receive the message from the message queue
    receive_message(msgqid, 1, mtext);

    // Print the message
    printf("%s\n", mtext);

    // Delete the message queue
    delete_message_queue(msgqid);

    return EXIT_SUCCESS;
}