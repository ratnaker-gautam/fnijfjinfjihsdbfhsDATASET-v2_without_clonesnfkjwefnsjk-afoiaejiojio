//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
struct message {
    long mtype;
    char mtext[256];
};

// Get the message queue id
int get_message_queue_id(key_t key) {
    int msgqid = msgget(key, IPC_CREAT | IPC_EXCL | 0600);
    if (msgqid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    return msgqid;
}

// Send a message to the message queue
void send_message(int msgqid, long mtype, char *mtext) {
    struct message message;
    message.mtype = mtype;
    strcpy(message.mtext, mtext);
    if (msgsnd(msgqid, &message, sizeof(message), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
}

// Receive a message from the message queue
void receive_message(int msgqid, long mtype, char *mtext) {
    struct message message;
    if (msgrcv(msgqid, &message, sizeof(message), mtype, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }
    strcpy(mtext, message.mtext);
}

// Main function
int main(int argc, char **argv) {
    // Get the message queue key
    key_t key = ftok(".", 'a');

    // Get the message queue id
    int msgqid = get_message_queue_id(key);

    // Send a message to the message queue
    send_message(msgqid, 1, "Hello, world!");

    // Receive a message from the message queue
    char mtext[256];
    receive_message(msgqid, 1, mtext);

    // Print the received message
    printf("%s\n", mtext);

    // Remove the message queue
    if (msgctl(msgqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}