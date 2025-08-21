//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message;

int main() {
    int msqid;
    key_t key = 1234;
    message msg;

    // create message queue
    msqid = msgget(key, 0666 | IPC_CREAT);
    if (msqid == -1) {
        printf("Error creating message queue.\n");
        exit(1);
    }

    // send message to queue
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
        printf("Error sending message.\n");
        exit(1);
    }

    // receive message from queue
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
        printf("Error receiving message.\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    // remove message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue.\n");
        exit(1);
    }

    return 0;
}