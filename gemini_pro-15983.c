//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 1234

struct msgbuf {
    long mtype;
    char mtext[256];
};

int main() {
    int msqid;
    struct msgbuf msg;

    // Create a message queue
    if ((msqid = msgget(MSGKEY, IPC_CREAT | 0666)) == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Fork a child process
    switch (fork()) {
        case -1:
            perror("fork");
            exit(EXIT_FAILURE);
        case 0:  // Child process
            // Send a message to the parent process
            msg.mtype = 1;
            snprintf(msg.mtext, sizeof(msg.mtext), "Hello from the child process!");
            if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
                perror("msgsnd");
                exit(EXIT_FAILURE);
            }
            // Print a message to the console
            printf("Child process: Sent message to parent\n");
            exit(EXIT_SUCCESS);
        default:  // Parent process
            // Receive a message from the child process
            if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
                perror("msgrcv");
                exit(EXIT_FAILURE);
            }
            // Print the message to the console
            printf("Parent process: Received message from child: %s\n", msg.mtext);
            // Wait for the child process to terminate
            wait(NULL);
            exit(EXIT_SUCCESS);
    }

    // Remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }

    return 0;
}