//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100

typedef struct msgbuf {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message_buffer;

int main() {
    int msqid;
    key_t key;
    int msg_size;
    message_buffer buffer;

    // create a unique key
    key = ftok(".", 65);

    // create the message queue
    if ((msqid = msgget(key, IPC_CREAT | 0666)) == -1) {
        printf("Error: Failed to create message queue.\n");
        exit(1);
    }

    printf("Message queue created with ID: %d\n", msqid);

    // send a message to the queue
    strcpy(buffer.mtext, "Hello, world!");
    buffer.mtype = 1;

    if (msgsnd(msqid, &buffer, strlen(buffer.mtext), 0) == -1) {
        printf("Error: Failed to send message.\n");
        exit(1);
    }

    printf("Message sent.\n");

    // receive a message from the queue
    if (msgrcv(msqid, &buffer, MAX_MSG_SIZE, 0, 0) == -1) {
        printf("Error: Failed to receive message.\n");
        exit(1);
    }

    printf("Received message: %s\n", buffer.mtext);

    return 0;
}