//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_SIZE 1024

typedef struct {
    long msg_type;
    char msg_text[MSG_SIZE];
} message_t;

int main(int argc, char **argv) {
    int msqid;
    key_t key;
    message_t msg;

    // Create a message queue with a unique key
    key = ftok(argv[0], 'a');
    msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Send a message to the message queue
    msg.msg_type = 1;
    strcpy(msg.msg_text, "Hello from parent");
    if (msgsnd(msqid, &msg, sizeof(message_t), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Create a child process
    pid_t child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    if (child_pid == 0) {
        // Child process

        // Receive a message from the message queue
        if (msgrcv(msqid, &msg, sizeof(message_t), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // Print the message
        printf("Child received message: %s\n", msg.msg_text);

        // Send a reply message to the parent
        msg.msg_type = 2;
        strcpy(msg.msg_text, "Hello from child");
        if (msgsnd(msqid, &msg, sizeof(message_t), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
    } else {
        // Parent process

        // Wait for the child process to finish
        wait(NULL);

        // Receive a message from the child process
        if (msgrcv(msqid, &msg, sizeof(message_t), 0, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }

        // Print the message
        printf("Parent received message: %s\n", msg.msg_text);
    }

    // Delete the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}