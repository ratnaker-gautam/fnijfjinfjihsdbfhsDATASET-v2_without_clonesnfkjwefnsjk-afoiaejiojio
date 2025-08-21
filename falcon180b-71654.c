//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1000

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    int msqid;
    key_t key = 1234;
    int msg_size = sizeof(message) - sizeof(long);

    // Create a message queue with key 1234
    if ((msqid = msgget(key, 0644 | IPC_CREAT)) == -1) {
        fprintf(stderr, "Error creating message queue\n");
        exit(1);
    }

    // Initialize message structure
    message msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, World!");

    // Send message to the queue
    if (msgsnd(msqid, &msg, msg_size, 0) == -1) {
        fprintf(stderr, "Error sending message\n");
        exit(2);
    }

    // Receive message from the queue
    message received_msg;
    if (msgrcv(msqid, &received_msg, msg_size, 1, 0) == -1) {
        fprintf(stderr, "Error receiving message\n");
        exit(3);
    }

    // Print received message
    printf("Received message: %s\n", received_msg.mtext);

    // Remove message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        fprintf(stderr, "Error removing message queue\n");
        exit(4);
    }

    return 0;
}