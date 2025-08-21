//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100

/* Message structure */
typedef struct {
    long mtype; /* message type */
    char mtext[MAX_MSG_SIZE]; /* message text */
} message;

/* Function to print the message */
void print_message(message *msg) {
    printf("Message type: %ld\n", msg->mtype);
    printf("Message text: %s\n", msg->mtext);
}

int main() {
    int msg_id;
    key_t key;
    message msg;

    /* Create a unique key */
    key = ftok(".", 'a');

    /* Get a message queue identifier */
    msg_id = msgget(key, 0666 | IPC_CREAT);

    if (msg_id == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    /* Send a message to the queue */
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    /* Receive a message from the queue */
    if (msgrcv(msg_id, &msg, sizeof(msg), 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    /* Print the received message */
    print_message(&msg);

    return 0;
}