//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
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
    pid_t pid;

    // create a message queue
    msqid = msgget(MSGKEY, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // fork a child process
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // Romeo (parent process)
    if (pid > 0) {
        printf("Romeo: Hello, Juliet!\n");
        printf("Romeo: What is your name?\n");

        // receive a message from Juliet
        if (msgrcv(msqid, &msg, sizeof(msg.mtext), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // print Juliet's name
        printf("Romeo: Your name is %s?\n", msg.mtext);
        printf("Romeo: I love you, Juliet!\n");

        // send a message to Juliet
        msg.mtype = 2;
        strcpy(msg.mtext, "I love you too, Romeo!");
        if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
    }
    // Juliet (child process)
    else {
        printf("Juliet: Hello, Romeo!\n");
        printf("Juliet: My name is Juliet.\n");

        // send a message to Romeo
        msg.mtype = 1;
        strcpy(msg.mtext, "My name is Juliet.");
        if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        // receive a message from Romeo
        if (msgrcv(msqid, &msg, sizeof(msg.mtext), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // print Romeo's message
        printf("Juliet: Romeo says %s?\n", msg.mtext);
        printf("Juliet: I love you too, Romeo!\n");
    }

    // remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}