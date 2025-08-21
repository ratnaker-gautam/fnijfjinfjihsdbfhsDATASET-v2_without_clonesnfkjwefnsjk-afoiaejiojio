//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100
#define MSG_QUEUE_KEY 9876
#define TRUE 1
#define FALSE 0

typedef struct msgbuf {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} msgbuf;

int main() {
    int msgid;
    msgbuf msg;
    char buf[MAX_MSG_SIZE];

    //Create a message queue
    msgid = msgget(MSG_QUEUE_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    //Send a message to the queue
    strcpy(buf, "Hello, world!");
    msg.mtype = 1;
    strcpy(msg.mtext, buf);
    if (msgsnd(msgid, &msg, strlen(buf), IPC_NOWAIT) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    //Receive a message from the queue
    if (msgrcv(msgid, &msg, MAX_MSG_SIZE, 1, IPC_NOWAIT) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    //Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}