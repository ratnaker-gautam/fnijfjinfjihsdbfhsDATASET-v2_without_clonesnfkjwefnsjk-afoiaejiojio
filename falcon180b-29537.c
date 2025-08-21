//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: expert-level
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
} message_t;

int main() {
    int msgid, msgsz;
    key_t key = ftok(".", 'a');
    message_t msgbuf;

    // Create the message queue
    if ((msgid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Initialize the message buffer
    msgbuf.mtype = 1;
    strcpy(msgbuf.mtext, "Hello, world!");

    // Send the message
    if (msgsnd(msgid, &msgbuf, MAX_SIZE, 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive the message
    if (msgrcv(msgid, &msgbuf, MAX_SIZE, 0, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", msgbuf.mtext);

    // Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}