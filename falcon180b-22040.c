//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 1000

// Structure for message queue
struct msg_st {
    long mtype; // Message type
    char mtext[MAX_SIZE]; // Message text
};

// Main function
int main(int argc, char *argv[]) {
    int msg_id;
    key_t key;
    struct msg_st msg;

    // Get unique key
    key = ftok(".", 65);

    // Create message queue
    if ((msg_id = msgget(key, IPC_CREAT | 0666)) == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send message to queue
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    if (msgsnd(msg_id, &msg, sizeof(struct msg_st), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive message from queue
    struct msg_st received_msg;
    if (msgrcv(msg_id, &received_msg, sizeof(struct msg_st), 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    // Print received message
    printf("Received message: %s\n", received_msg.mtext);

    // Remove message queue
    if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}