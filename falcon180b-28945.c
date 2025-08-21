//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: intelligent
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
    int ret;

    // Create a key for the message queue
    key = ftok(".", 65);

    // Create the message queue
    msgid = msgget(key, IPC_CREAT | 0666);

    // Check if message queue was successfully created
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send a message to the queue
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    ret = msgsnd(msgid, &msg, sizeof(msg.mtext), 0);

    // Check if message was successfully sent
    if (ret == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive a message from the queue
    ret = msgrcv(msgid, &msg, sizeof(msg.mtext), 0, 0);

    // Check if message was successfully received
    if (ret == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", msg.mtext);

    return 0;
}