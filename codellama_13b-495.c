//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG 1024

// Structure to store message
struct msgbuf {
    long mtype;
    char mtext[MAX_MSG];
};

int main() {
    // Initialize message queue
    int msqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Parent process
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        struct msgbuf msg;
        msg.mtype = 1;
        sprintf(msg.mtext, "Hello, world!");
        if (msgsnd(msqid, &msg, sizeof(msg), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
        printf("Child process sent message.\n");
    } else {
        // Parent process
        struct msgbuf msg;
        if (msgrcv(msqid, &msg, sizeof(msg), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }
        printf("Parent process received message: %s\n", msg.mtext);
    }

    // Clean up
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}