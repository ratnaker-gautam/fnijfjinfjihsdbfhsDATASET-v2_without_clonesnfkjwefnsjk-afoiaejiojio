//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: relaxed
#include <stdlib.h>
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
struct message {
    long mtype;
    char mtext[100];
};

// Main function
int main() {
    // Create a message queue
    int msg_qid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (msg_qid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Create a child process
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    // Parent process sends a message to the child process
    if (pid > 0) {
        struct message msg;
        msg.mtype = 1;
        snprintf(msg.mtext, sizeof(msg.mtext), "Hello from parent (%d)", getpid());
        if (msgsnd(msg_qid, &msg, sizeof(msg), 0) == -1) {
            perror("msgsnd");
            exit(EXIT_FAILURE);
        }

        // Wait for the child process to finish
        wait(NULL);
    }
    // Child process receives a message from the parent process
    else {
        struct message msg;
        if (msgrcv(msg_qid, &msg, sizeof(msg), 1, 0) == -1) {
            perror("msgrcv");
            exit(EXIT_FAILURE);
        }

        printf("Child received: %s\n", msg.mtext);
    }

    // Remove the message queue
    if (msgctl(msg_qid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}