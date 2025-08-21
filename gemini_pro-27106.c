//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
typedef struct {
    long mtype;
    char mtext[1024];
} message_t;

// Define the message queue key
#define MSGQ_KEY 1234

int main() {
    // Create the message queue
    int msgqid = msgget(MSGQ_KEY, IPC_CREAT | 0666);

    if (msgqid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }

    // Create the message
    message_t message;
    message.mtype = 1;
    strcpy(message.mtext, "Hark, fair sir! A message from the minstrel!");

    // Send the message
    if (msgsnd(msgqid, &message, sizeof(message), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }

    // Wait for a response
    if (msgrcv(msgqid, &message, sizeof(message), 2, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("The king replies: %s\n", message.mtext);

    // Cleanup
    msgctl(msgqid, IPC_RMID, NULL);

    return 0;
}