//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MSG_KEY 12345

typedef struct {
    long mtype;
    char mtext[256];
} message_t;

int main() {
    // Create a message queue
    int msqid = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msqid == -1) {
        perror("msgget() failed");
        return -1;
    }

    // Create a message buffer
    message_t msg;

    // Receive a message from the queue
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 0, 0) == -1) {
        perror("msgrcv() failed");
        return -1;
    }

    // Print the message
    printf("Received message: %s\n", msg.mtext);

    // Send a message to the queue
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello from the other side!");
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) == -1) {
        perror("msgsnd() failed");
        return -1;
    }

    // Delete the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl() failed");
        return -1;
    }

    return 0;
}