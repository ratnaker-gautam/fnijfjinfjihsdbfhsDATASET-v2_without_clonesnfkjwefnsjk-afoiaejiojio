//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
typedef struct {
    long mtype;
    char mtext[1024];
} message_t;

// Define the message queue key
#define MSGQ_KEY 12345

int main() {
    // Create a message queue
    int msgq_id = msgget(MSGQ_KEY, IPC_CREAT | IPC_EXCL | 0666);
    if (msgq_id < 0) {
        perror("msgget");
        exit(1);
    }

    // Send a message to the queue
    message_t msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    int ret = msgsnd(msgq_id, &msg, sizeof(msg.mtext), 0);
    if (ret < 0) {
        perror("msgsnd");
        exit(1);
    }

    // Receive a message from the queue
    message_t msg_received;
    ret = msgrcv(msgq_id, &msg_received, sizeof(msg_received.mtext), 1, 0);
    if (ret < 0) {
        perror("msgrcv");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", msg_received.mtext);

    // Clean up
    msgctl(msgq_id, IPC_RMID, NULL);

    return 0;
}