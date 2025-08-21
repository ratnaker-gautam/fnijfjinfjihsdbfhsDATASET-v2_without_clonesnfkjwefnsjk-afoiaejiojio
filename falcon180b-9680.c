//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_MSG_SIZE 100

// Structure for messages
typedef struct {
    char text[MAX_MSG_SIZE];
} message;

// Main function
int main(int argc, char *argv[]) {
    // Variables for IPC
    int msgid;
    key_t key;
    int msqid;
    message msg;

    // Get a unique key
    key = ftok(".", 65);

    // Create the message queue
    if ((msqid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send a message
    strcpy(msg.text, "Hello, world!");
    if (msgsnd(msqid, &msg, strlen(msg.text), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive a message
    if (msgrcv(msqid, &msg, MAX_MSG_SIZE, 0, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.text);

    // Remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}