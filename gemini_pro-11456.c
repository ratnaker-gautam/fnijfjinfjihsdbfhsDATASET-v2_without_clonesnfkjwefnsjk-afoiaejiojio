//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 1234

struct msgbuf {
    long mtype;       /* message type, must be > 0 */
    char mtext[100];    /* message data */
};

int main() {
    int msqid;
    struct msgbuf msg;
    key_t key;

    /* Create a unique key for the message queue. */
    key = ftok(".", MSGKEY);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    /* Create the message queue. */
    msqid = msgget(key, IPC_CREAT | 0644);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    /* Send a message to the message queue. */
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    /* Receive a message from the message queue. */
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    /* Print the message. */
    printf("Received message: %s\n", msg.mtext);

    /* Remove the message queue. */
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}