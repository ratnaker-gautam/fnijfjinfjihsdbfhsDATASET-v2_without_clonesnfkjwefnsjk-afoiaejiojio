//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX 100

typedef struct {
    long mtype;
    char mtext[MAX];
} message;

int main() {
    int msgid;
    key_t key;
    message msg;
    char *ptr;

    // create key
    key = ftok(".", 'a');

    // get unique identifier for the message queue
    msgid = msgget(key, 0666 | IPC_CREAT);

    // check if message queue is created successfully
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // send message to the queue
    strcpy(msg.mtext, "Hello World!");
    msg.mtype = 1;
    if (msgsnd(msgid, &msg, strlen(msg.mtext), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    printf("Message sent successfully\n");

    // receive message from the queue
    if (msgrcv(msgid, &msg, MAX, 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    exit(0);
}