//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    int msgid;
    key_t key;
    message msg;

    // Create a new message queue
    msgid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msgid < 0) {
        printf("Error creating message queue\n");
        return 1;
    }

    // Get the key for the message queue
    key = ftok(".", 'a');

    // Send a message to the queue
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    if (msgsnd(msgid, &msg, MAX_SIZE, 0) < 0) {
        printf("Error sending message\n");
        return 1;
    }

    // Receive a message from the queue
    if (msgrcv(msgid, &msg, MAX_SIZE, 1, 0) < 0) {
        printf("Error receiving message\n");
        return 1;
    } else {
        printf("Received message: %s\n", msg.mtext);
    }

    // Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) < 0) {
        printf("Error removing message queue\n");
        return 1;
    }

    return 0;
}