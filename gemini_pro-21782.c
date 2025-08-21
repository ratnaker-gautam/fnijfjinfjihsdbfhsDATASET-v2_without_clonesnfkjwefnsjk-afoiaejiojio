//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
typedef struct {
    long mtype;
    char mtext[256];
} message_t;

// Create a message queue
int create_message_queue() {
    key_t key = ftok("message_queue.key", 1);
    int msgqid = msgget(key, IPC_CREAT | 0666);
    if (msgqid == -1) {
        perror("msgget");
        exit(1);
    }
    return msgqid;
}

// Send a message to the message queue
void send_message(int msgqid, long mtype, char *mtext) {
    message_t msg;
    msg.mtype = mtype;
    strcpy(msg.mtext, mtext);
    if (msgsnd(msgqid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
        perror("msgsnd");
        exit(1);
    }
}

// Receive a message from the message queue
void receive_message(int msgqid, long mtype, char *mtext) {
    message_t msg;
    if (msgrcv(msgqid, &msg, sizeof(msg.mtext), mtype, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }
    strcpy(mtext, msg.mtext);
}

// Main function
int main() {
    // Create a message queue
    int msgqid = create_message_queue();

    // Fork a child process
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // Child process

        // Send a message to the message queue
        send_message(msgqid, 1, "Hello from the child process!");

        // Exit the child process
        exit(0);
    } else {
        // Parent process

        // Receive a message from the message queue
        char mtext[256];
        receive_message(msgqid, 1, mtext);

        // Print the message
        printf("Message from the child process: %s\n", mtext);
    }

    // Exit the parent process
    exit(0);
}