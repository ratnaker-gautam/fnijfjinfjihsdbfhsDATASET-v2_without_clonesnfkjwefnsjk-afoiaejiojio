//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100
#define QUEUE_KEY 1234
#define QUEUE_PERM 0666

typedef struct msg_buf {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} msg_buf_t;

int main() {
    int msgq_id;
    msg_buf_t msg_buf;
    char read_buffer[MAX_MSG_SIZE];
    int msg_size;
    int i;

    // Create message queue
    msgq_id = msgget(QUEUE_KEY, QUEUE_PERM);
    if (msgq_id == -1) {
        printf("Failed to create message queue.\n");
        exit(1);
    }

    // Initialize message buffer
    memset(&msg_buf, 0, sizeof(msg_buf_t));

    // Send messages to queue
    for (i = 0; i < 10; i++) {
        sprintf(msg_buf.mtext, "Message %d", i);
        msg_buf.mtype = i;
        if (msgsnd(msgq_id, &msg_buf, MAX_MSG_SIZE, 0) == -1) {
            printf("Failed to send message %d.\n", i);
            exit(1);
        }
        printf("Sent message %d.\n", i);
    }

    // Receive messages from queue
    while (1) {
        if (msgrcv(msgq_id, &msg_buf, MAX_MSG_SIZE, 0, 0) == -1) {
            printf("Failed to receive message.\n");
            exit(1);
        }
        msg_size = strlen(msg_buf.mtext);
        if (msg_size > 0) {
            printf("Received message: %s\n", msg_buf.mtext);
        } else {
            printf("No more messages in queue.\n");
            break;
        }
    }

    // Remove message queue
    if (msgctl(msgq_id, IPC_RMID, NULL) == -1) {
        printf("Failed to remove message queue.\n");
        exit(1);
    }

    return 0;
}