//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 1024
#define PROJECT_ID 9876

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message_t;

int main() {
    int msgid;
    key_t key;
    message_t msg;

    // Create a new message queue
    msgid = msgget(IPC_PRIVATE, 0644 | IPC_CREAT);
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Set the project ID
    key = ftok("/home/user/project", PROJECT_ID);

    // Attach to the message queue
    if (msgctl(msgid, IPC_SET, &key) == -1) {
        printf("Error setting message queue key\n");
        exit(1);
    }

    // Send a message to the queue
    strcpy(msg.mtext, "Hello, World!");
    msg.mtype = 1;
    if (msgsnd(msgid, &msg, MAX_SIZE, 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive a message from the queue
    if (msgrcv(msgid, &msg, MAX_SIZE, 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    return 0;
}