//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Defining the IPC key.
#define IPCKEY (key_t)1234

// Defining the IPC message structure.
struct ipc_message {
    long mtype;
    char mtext[256];
};

int main(void) {
    // Creating a message queue.
    int msqid = msgget(IPCKEY, IPC_CREAT | 0666);
    if (msqid < 0) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Sending a message to the queue.
    struct ipc_message message;
    message.mtype = 1;
    strcpy(message.mtext, "Hello world!");
    if (msgsnd(msqid, &message, sizeof(message.mtext), 0) < 0) {
        perror("msgsnd");
        return EXIT_FAILURE;
    }

    // Receiving a message from the queue.
    if (msgrcv(msqid, &message, sizeof(message.mtext), 2, 0) < 0) {
        perror("msgrcv");
        return EXIT_FAILURE;
    }

    // Printing the received message.
    printf("Received message: %s\n", message.mtext);

    // Destroying the message queue.
    if (msgctl(msqid, IPC_RMID, NULL) < 0) {
        perror("msgctl");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}