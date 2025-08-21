//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100
#define MSG_QUEUE_KEY 1234
#define MSG_TYPE_REQUEST 1
#define MSG_TYPE_RESPONSE 2

typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message_t;

int main() {
    int msg_id;
    key_t key = MSG_QUEUE_KEY;
    int msg_queue_id;
    message_t request_msg;
    message_t response_msg;

    // Create message queue
    if ((msg_queue_id = msgget(key, 0666 | IPC_CREAT)) == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send request message
    request_msg.mtype = MSG_TYPE_REQUEST;
    strcpy(request_msg.mtext, "What is the meaning of life?");
    if (msgsnd(msg_queue_id, &request_msg, sizeof(request_msg), 0) == -1) {
        printf("Error sending request message\n");
        exit(1);
    }

    // Wait for response message
    if (msgrcv(msg_queue_id, &response_msg, sizeof(response_msg), MSG_TYPE_RESPONSE, 0) == -1) {
        printf("Error receiving response message\n");
        exit(1);
    }

    // Print response message
    printf("Response: %s\n", response_msg.mtext);

    // Clean up
    if (msgctl(msg_queue_id, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}