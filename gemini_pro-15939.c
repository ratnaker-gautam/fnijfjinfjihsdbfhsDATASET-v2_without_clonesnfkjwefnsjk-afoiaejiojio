//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// The size of the message queue.
#define MSGQ_SIZE 10

// The message queue key.
#define MSGQ_KEY 1234

// The message queue structure.
typedef struct {
    long type;
    char message[MSGQ_SIZE];
} message_t;

// The main function.
int main(int argc, char *argv[]) {
    // Create the message queue.
    int msgqid = msgget(MSGQ_KEY, IPC_CREAT | 0666);
    if (msgqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Send a message to the message queue.
    message_t message;
    message.type = 1;
    strcpy(message.message, "Hello, world!");
    if (msgsnd(msgqid, &message, sizeof(message) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Receive a message from the message queue.
    if (msgrcv(msgqid, &message, sizeof(message) - sizeof(long), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    // Print the message.
    printf("Received message: %s\n", message.message);

    // Remove the message queue.
    if (msgctl(msgqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}