//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX 10

typedef struct {
    long mtype;
    char mtext[80];
} message;

int main() {
    int msgid;
    key_t key;
    message msg;
    int i;

    // Generate a unique key for the message queue
    key = ftok(".", 65);

    // Create the message queue
    if ((msgid = msgget(key, IPC_CREAT | 0666)) == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Initialize the message structure
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");

    // Send the message to the queue
    if (msgsnd(msgid, &msg, sizeof(msg.mtext), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive the message from the queue
    if (msgrcv(msgid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", msg.mtext);

    // Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}