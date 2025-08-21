//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: expert-level
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MSGKEY 123456L

struct mymsgbuf {
    long mtype;
    char mtext[200];
};

int main() {
    int msqid;
    key_t key;
    struct mymsgbuf msg;

    key = MSGKEY;

    if ((msqid = msgget(key, IPC_CREAT | 0644)) < 0) {
        perror("msgget");
        exit(1);
    }

    printf("Enter a message to send: ");
    fgets(msg.mtext, sizeof(msg.mtext), stdin);

    msg.mtype = 1;

    if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) < 0) {
        perror("msgsnd");
        exit(1);
    }

    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0) < 0) {
        perror("msgrcv");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    if (msgctl(msqid, IPC_RMID, NULL) < 0) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}