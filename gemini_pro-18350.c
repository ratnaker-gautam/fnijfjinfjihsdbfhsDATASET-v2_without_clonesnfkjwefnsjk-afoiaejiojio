//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 1234

struct msgbuf {
    long mtype;
    char mtext[100];
};

int main() {
    int msqid;
    struct msgbuf msg;
    key_t key;
    int i;

    // create a message queue
    key = MSGKEY;
    msqid = msgget(key, IPC_CREAT | 0644);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // send a message to the queue
    msg.mtype = 1;
    snprintf(msg.mtext, sizeof(msg.mtext), "Hello, world!");
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // receive a message from the queue
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    // print the message
    printf("Received message: %s\n", msg.mtext);

    // remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}