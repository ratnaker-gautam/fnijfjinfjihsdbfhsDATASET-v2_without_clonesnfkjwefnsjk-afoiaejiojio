//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX 1000
#define MSG_QUEUE_KEY 5678
#define MSG_TYPE_READ 1
#define MSG_TYPE_WRITE 2
#define MSG_TYPE_ERROR 3

typedef struct {
    long mtype;
    char mtext[MAX];
} message;

int main() {
    int msgid;
    message msg;
    char *msg_ptr;
    int i;

    // Create message queue
    msgid = msgget(MSG_QUEUE_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Initialize message structure
    msg.mtype = MSG_TYPE_READ;
    strcpy(msg.mtext, "Hello, world!");

    // Send message to queue
    if (msgsnd(msgid, &msg, strlen(msg.mtext), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive message from queue
    if (msgrcv(msgid, &msg, MAX, 0, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    // Print received message
    printf("Received message: %s\n", msg.mtext);

    // Clean up message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}