//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_MSG_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message;

int main() {
    int msgid;
    key_t key;
    message msg;
    int msgsize;

    // Create a key for the message queue
    key = ftok("message_queue", 65);

    // Get a unique identifier for the message queue
    if ((msgid = msgget(key, 0644 | IPC_CREAT)) == -1) {
        fprintf(stderr, "Error creating message queue.\n");
        exit(EXIT_FAILURE);
    }

    // Initialize the message structure
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");

    // Send the message to the message queue
    if (msgsnd(msgid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
        fprintf(stderr, "Error sending message.\n");
        exit(EXIT_FAILURE);
    }

    // Receive the message from the message queue
    if (msgrcv(msgid, &msg, MAX_MSG_SIZE, 1, 0) == -1) {
        fprintf(stderr, "Error receiving message.\n");
        exit(EXIT_FAILURE);
    }

    // Print the received message
    printf("Received message: %s\n", msg.mtext);

    // Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        fprintf(stderr, "Error removing message queue.\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}