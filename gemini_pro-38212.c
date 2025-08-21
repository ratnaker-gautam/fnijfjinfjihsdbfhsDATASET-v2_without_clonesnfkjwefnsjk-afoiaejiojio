//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MSG_SIZE 1024

struct msg_buf {
    long mtype;
    char mtext[MSG_SIZE];
};

int main() {
    int msgid;
    struct msg_buf msg;

    // Create a message queue
    msgid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (msgid == -1) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Send a message to the queue
   sprintf(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    if (msgsnd(msgid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
        perror("msgsnd");
        return EXIT_FAILURE;
    }

    // Receive a message from the queue
     if (msgrcv(msgid, &msg, MSG_SIZE, 0, 0) == -1) {
        perror("msgrcv");
        return EXIT_FAILURE;
    }

    // Print the message
    printf("Received message: %s\n", msg.mtext);

    // Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}