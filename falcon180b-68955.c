//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX 10

typedef struct {
    long mtype;
    char mtext[MAX];
} message;

int main() {
    int msqid;
    key_t key;
    message msg;

    // generate a unique key for this program
    key = ftok(".", 'a');

    // create a message queue
    if ((msqid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        printf("Error: Unable to create message queue\n");
        exit(1);
    }

    // send a message to the queue
    sprintf(msg.mtext, "Hello, World!");
    msg.mtype = 1;
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
        printf("Error: Unable to send message\n");
        exit(1);
    }

    // receive a message from the queue
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
        printf("Error: Unable to receive message\n");
        exit(1);
    }

    // print the received message
    printf("Received message: %s\n", msg.mtext);

    // remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        printf("Error: Unable to remove message queue\n");
        exit(1);
    }

    return 0;
}