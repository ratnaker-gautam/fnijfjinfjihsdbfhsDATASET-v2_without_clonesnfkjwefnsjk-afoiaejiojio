//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 100

// structure for message queue
typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    int msqid;
    key_t key;
    message msg;

    // create a key
    key = ftok(".", 'A');

    // create message queue
    if((msqid = msgget(key, 0666|IPC_CREAT)) == -1) {
        printf("Error creating message queue.\n");
        exit(1);
    }

    // send message to the queue
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    if(msgsnd(msqid, &msg, MAX_SIZE, 0) == -1) {
        printf("Error sending message.\n");
        exit(1);
    }

    // receive message from the queue
    if(msgrcv(msqid, &msg, MAX_SIZE, 1, 0) == -1) {
        printf("Error receiving message.\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    // remove message queue
    if(msgctl(msqid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue.\n");
        exit(1);
    }

    return 0;
}