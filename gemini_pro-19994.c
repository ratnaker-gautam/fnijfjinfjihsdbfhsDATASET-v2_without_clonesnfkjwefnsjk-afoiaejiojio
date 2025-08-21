//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 123456L

struct msgbuf {
    long mtype;
    char mtext[200];
};

int main() {
    int msqid;
    struct msgbuf msg;
    key_t key;

    // Get the message queue key.
    key = MSGKEY;

    // Create the message queue if it doesn't exist.
    if ((msqid = msgget(key, IPC_CREAT | 0666)) < 0) {
        perror("msgget");
        exit(1);
    }

    // Send a message to the message queue.
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) < 0) {
        perror("msgsnd");
        exit(1);
    }

    // Receive a message from the message queue.
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 0, 0) < 0) {
        perror("msgrcv");
        exit(1);
    }

    // Print the message.
    printf("Received message: %s\n", msg.mtext);

    // Remove the message queue.
    if (msgctl(msqid, IPC_RMID, NULL) < 0) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}