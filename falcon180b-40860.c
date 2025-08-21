//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    int msgid;
    key_t key;
    message msg;

    // Create a new message queue
    if ((msgid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT)) == -1) {
        perror("msgget");
        exit(1);
    }

    // Set the key for the message queue
    if ((key = ftok("/tmp", 65)) == -1) {
        perror("ftok");
        exit(1);
    }

    // Send a message to the queue
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msgid, &msg, MAX_SIZE, 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    printf("Message sent.\n");

    // Receive a message from the queue
    if (msgrcv(msgid, &msg, MAX_SIZE, 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    return 0;
}