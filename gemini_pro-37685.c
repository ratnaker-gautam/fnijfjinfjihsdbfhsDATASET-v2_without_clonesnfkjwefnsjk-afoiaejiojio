//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <string.h>

#define IPC_KEY 0x1234

typedef struct {
    long type;
    char name[256];
    char number[256];
} message_t;

int main() {
    int msgid;
    message_t msg;
    pid_t pid;

    // Create a message queue
    msgid = msgget(IPC_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Fork a child process
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    // Child process (server)
    if (pid == 0) {
        while (1) {
            // Receive a message from the message queue
            if (msgrcv(msgid, &msg, sizeof(message_t), 0, 0) == -1) {
                perror("msgrcv");
                exit(1);
            }

            // Print the received message
            printf("Received message: type=%ld, name=%s, number=%s\n", msg.type, msg.name, msg.number);
        }
    }

    // Parent process (client)
    else {
        // Send a message to the message queue
        msg.type = 1;
        strcpy(msg.name, "John Doe");
        strcpy(msg.number, "123-456-7890");
        if (msgsnd(msgid, &msg, sizeof(message_t), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        // Wait for the child process to terminate
        wait(NULL);
    }

    // Remove the message queue
    msgctl(msgid, IPC_RMID, NULL);

    return 0;
}