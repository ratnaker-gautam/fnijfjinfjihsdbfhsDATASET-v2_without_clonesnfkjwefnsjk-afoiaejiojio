//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 1024
#define QUEUE_KEY 1234

typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message_t;

int main() {
    int msgid;
    key_t key = ftok("./", QUEUE_KEY);
    if (key == -1) {
        printf("Error getting key\n");
        return 1;
    }

    if ((msgid = msgget(key, 0644 | IPC_CREAT)) == -1) {
        printf("Error creating message queue\n");
        return 1;
    }

    message_t msg;
    memset(&msg, 0, sizeof(message_t));
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msgid, &msg, sizeof(message_t), 0) == -1) {
        printf("Error sending message\n");
        return 1;
    }

    message_t received_msg;
    memset(&received_msg, 0, sizeof(message_t));
    if (msgrcv(msgid, &received_msg, sizeof(message_t), 0, 0) == -1) {
        printf("Error receiving message\n");
        return 1;
    }

    printf("Received message: %s\n", received_msg.mtext);

    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        return 1;
    }

    return 0;
}