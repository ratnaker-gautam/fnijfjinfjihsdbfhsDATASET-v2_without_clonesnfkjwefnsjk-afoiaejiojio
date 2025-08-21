//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
struct message {
    long mtype;
    char mtext[100];
};

// Define the message queue key
#define MSG_KEY 1234

int main() {
    // Create the message queue
    int msgqid = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msgqid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Send a message to the message queue
    struct message msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msgqid, &msg, sizeof(msg), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the message queue
    struct message msg2;
    if (msgrcv(msgqid, &msg2, sizeof(msg), 2, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }

    // Print the message
    printf("Received message: %s\n", msg2.mtext);

    // Delete the message queue
    if (msgctl(msgqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }

    return 0;
}