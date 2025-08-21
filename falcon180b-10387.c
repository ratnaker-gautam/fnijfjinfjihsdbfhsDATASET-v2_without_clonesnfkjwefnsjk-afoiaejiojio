//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main(int argc, char *argv[]) {
    int msgid;
    key_t key;
    message msg;

    // Create a key for the message queue
    key = ftok(".", 'a');

    // Create the message queue
    msgid = msgget(key, 0666);

    // Check if message queue was created successfully
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send message to the message queue
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    msgsnd(msgid, &msg, sizeof(msg.mtext), 0);

    // Receive message from the message queue
    memset(&msg, 0, sizeof(msg));
    msgrcv(msgid, &msg, sizeof(msg.mtext), 1, 0);

    // Print received message
    printf("Received message: %s\n", msg.mtext);

    // Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}