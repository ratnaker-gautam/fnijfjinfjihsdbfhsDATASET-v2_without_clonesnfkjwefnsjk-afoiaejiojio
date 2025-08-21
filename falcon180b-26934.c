//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100
#define ID 9876

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    int msqid;
    key_t key;
    message msg;

    // Create the message queue
    key = ftok(".", ID);
    if (key == -1) {
        printf("Error creating key\n");
        exit(1);
    }

    if ((msqid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send a message
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;

    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive a message
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}