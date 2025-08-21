//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
typedef struct {
    long mtype;
    char mtext[100];
} message;

int main() {
    // Create a message queue
    int msqid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Create a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    // Child process sends a message to the parent process
    if (child_pid == 0) {
        message msg;
        msg.mtype = 1;
        strcpy(msg.mtext, "Hello from the child process!");

        if (msgsnd(msqid, &msg, sizeof(message), 0) == -1) {
            perror("msgsnd");
            return EXIT_FAILURE;
        }

        printf("Child process sent a message to the parent process.\n");
        exit(EXIT_SUCCESS);
    }
    // Parent process receives a message from the child process
    else {
        message msg;
        if (msgrcv(msqid, &msg, sizeof(message), 1, 0) == -1) {
            perror("msgrcv");
            return EXIT_FAILURE;
        }

        printf("Parent process received a message from the child process: %s\n", msg.mtext);

        // Remove the message queue
        if (msgctl(msqid, IPC_RMID, NULL) == -1) {
            perror("msgctl");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}