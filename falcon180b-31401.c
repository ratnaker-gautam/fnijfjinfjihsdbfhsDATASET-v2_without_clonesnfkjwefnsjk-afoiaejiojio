//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG 80

typedef struct {
    long mtype;
    char mtext[MAX_MSG];
} message;

int main() {
    int msgid;
    key_t key;
    message msg;

    // Create a new key for our message queue
    key = ftok(".",'m');

    // Get a message queue identifier
    msgid = msgget(key, 0666 | IPC_CREAT);

    // Check if the message queue was created successfully
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    while (1) {
        printf("Enter a message (up to 80 characters): ");
        fgets(msg.mtext, MAX_MSG, stdin);

        // Set the message type to 1
        msg.mtype = 1;

        // Send the message to the message queue
        if (msgsnd(msgid, &msg, MAX_MSG, 0) == -1) {
            printf("Error sending message\n");
            exit(1);
        }

        // Receive the message from the message queue
        if (msgrcv(msgid, &msg, MAX_MSG, 1, 0) == -1) {
            printf("Error receiving message\n");
            exit(1);
        }

        // Print the received message
        printf("Received message: %s\n", msg.mtext);
    }

    return 0;
}