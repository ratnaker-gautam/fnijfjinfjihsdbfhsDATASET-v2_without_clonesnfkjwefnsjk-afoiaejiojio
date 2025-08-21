//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
typedef struct {
    long mtype;
    char mtext[100];
} message_t;

// Define the message queue key
#define MSGQ_KEY 1234

int main() {
    // Create a message queue
    int msgq_id = msgget(MSGQ_KEY, IPC_CREAT | 0666);
    if (msgq_id == -1) {
        perror("msgget");
        exit(1);
    }

    // Send a message to the queue
    message_t msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msgq_id, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Receive a message from the queue
    message_t rcv_msg;
    if (msgrcv(msgq_id, &rcv_msg, sizeof(rcv_msg.mtext), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", rcv_msg.mtext);

    // Delete the message queue
    if (msgctl(msgq_id, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}