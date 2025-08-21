//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 1234

struct msgbuf {
    long mtype;
    char mtext[200];
};

int main() {
    int msqid;
    struct msgbuf msg;
    key_t key;

    key = MSGKEY;

    if ((msqid = msgget(key, IPC_CREAT | 0666)) < 0) {
        perror("msgget");
        exit(1);
    }

    printf("Enter a message to send: ");
    fgets(msg.mtext, sizeof(msg.mtext), stdin);

    msg.mtype = 1;

    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) < 0) {
        perror("msgsnd");
        exit(1);
    }

    printf("Message sent.\n");

    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 0, 0) < 0) {
        perror("msgrcv");
        exit(1);
    }

    printf("Message received: %s\n", msg.mtext);

    if (msgctl(msqid, IPC_RMID, NULL) < 0) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}