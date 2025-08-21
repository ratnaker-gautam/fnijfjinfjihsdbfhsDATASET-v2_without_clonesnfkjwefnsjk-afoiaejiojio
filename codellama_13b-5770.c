//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_BUF_SIZE 1024
#define MAX_MSG_SIZE 1024

struct msgbuf {
    long mtype;
    char mtext[MAX_MSG_SIZE];
};

int main(int argc, char *argv[]) {
    key_t key;
    int msqid;
    struct msgbuf msg;

    // create a unique key for the message queue
    key = ftok("/dev/null", 65);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // create a message queue with the unique key
    msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // send a message to the message queue
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msqid, &msg, sizeof(msg), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // receive a message from the message queue
    if (msgrcv(msqid, &msg, sizeof(msg), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    // print the received message
    printf("Received message: %s\n", msg.mtext);

    // remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}