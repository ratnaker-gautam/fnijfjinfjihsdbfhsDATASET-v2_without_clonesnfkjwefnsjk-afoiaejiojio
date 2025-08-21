//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
struct message {
    long mtype;
    char mtext[256];
};

int main() {
    // Create a message queue
    key_t key = ftok("main.c", 'a');
    int msgqid = msgget(key, IPC_CREAT | 0666);

    // Create a child process
    pid_t child_pid = fork();

    // Check if the child process was created successfully
    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    // Child process
    if (child_pid == 0) {
        // Send a message to the parent process
        struct message msg;
        msg.mtype = 1;
        strcpy(msg.mtext, "Hello from the child process");
        msgsnd(msgqid, &msg, sizeof(msg), 0);

        // Exit the child process
        exit(0);
    }

    // Parent process
    else {
        // Receive a message from the child process
        struct message msg;
        msgrcv(msgqid, &msg, sizeof(msg), 1, 0);

        // Print the message received from the child process
        printf("Message from the child process: %s\n", msg.mtext);

        // Remove the message queue
        msgctl(msgqid, IPC_RMID, NULL);
    }

    return 0;
}