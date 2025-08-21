//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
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

    key = ftok("shannon.c", 'a');
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    while (1) {
        printf("Enter a message to send: ");
        fgets(msg.mtext, sizeof(msg.mtext), stdin);

        msg.mtype = 1;
        if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        if (strcmp(msg.mtext, "quit") == 0) {
            break;
        }

        if (msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        printf("Received message: %s", msg.mtext);
    }

    msgctl(msqid, IPC_RMID, NULL);

    return 0;
}