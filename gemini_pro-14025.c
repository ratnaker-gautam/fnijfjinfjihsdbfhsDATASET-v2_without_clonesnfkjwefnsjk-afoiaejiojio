//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Message queue structure
struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

int main() {
    // Create a message queue
    key_t key = ftok("progfile", 65);
    int msgid = msgget(key, IPC_CREAT | 0666);

    // Fork a child process
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    // Parent process
    if (pid > 0) {
        // Send a message to the child process
        struct msg_buffer msg;
        msg.msg_type = 1;
        strcpy(msg.msg_text, "Hello from parent");

        if (msgsnd(msgid, &msg, sizeof(msg), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        // Wait for the child process to finish
        wait(NULL);
    }

    // Child process
    else {
        // Receive a message from the parent process
        struct msg_buffer msg;
        if (msgrcv(msgid, &msg, sizeof(msg), 1, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // Print the message received from the parent process
        printf("Message received from parent: %s\n", msg.msg_text);
    }

    // Remove the message queue
    msgctl(msgid, IPC_RMID, NULL);

    return 0;
}