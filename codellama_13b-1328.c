//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: asynchronous
// IPC Asynchronous Example Program

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define message structure
typedef struct {
    long mtype;
    char mtext[BUFSIZ];
} message_t;

int main() {
    // Create a message queue
    int msqid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Define message
    message_t msg = {
        .mtype = 1,
        .mtext = "Hello, world!"
    };

    // Send message
    if (msgsnd(msqid, &msg, sizeof(msg), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }

    // Wait for a message
    message_t msg2;
    if (msgrcv(msqid, &msg2, sizeof(msg2), 1, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }

    // Print message
    printf("Received message: %s\n", msg2.mtext);

    // Clean up
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }

    return 0;
}