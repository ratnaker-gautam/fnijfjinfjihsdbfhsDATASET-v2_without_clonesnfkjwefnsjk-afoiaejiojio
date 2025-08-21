//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX 100

typedef struct {
    long type;
    char text[MAX];
} message;

int main() {
    int msqid;
    key_t key;
    message msg;

    // generate a unique key for the message queue
    key = ftok(".", 65);

    // create the message queue
    msqid = msgget(key, IPC_CREAT | 0666);

    if (msqid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // send a message to the queue
    strcpy(msg.text, "Hello, World!");
    msg.type = 1;

    if (msgsnd(msqid, &msg, sizeof(msg.text), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // receive a message from the queue
    if (msgrcv(msqid, &msg, sizeof(msg.text), 0, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.text);

    return 0;
}