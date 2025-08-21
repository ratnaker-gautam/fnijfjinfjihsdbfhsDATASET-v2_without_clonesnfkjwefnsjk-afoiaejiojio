//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG 100
#define MSG_KEY 1234
#define MSG_ID 1

typedef struct msgbuf {
    long mtype;
    char mtext[MAX_MSG];
} message_buffer;

int main() {
    int msgid;
    key_t key;
    message_buffer msg;

    // Create a message queue with the given key
    key = ftok("/tmp", MSG_KEY);
    msgid = msgget(key, IPC_CREAT | IPC_EXCL | 0666);

    // Check if the message queue was created successfully
    if (msgid == -1) {
        printf("Error creating message queue.\n");
        exit(1);
    }

    while (1) {
        // Wait for a message to be sent to the queue
        if (msgrcv(msgid, &msg, MAX_MSG, MSG_ID, 0) == -1) {
            printf("Error receiving message.\n");
            exit(1);
        }

        // Print the received message
        printf("Message received: %s\n", msg.mtext);

        // Send a response message back to the sender
        strcpy(msg.mtext, "Response message");
        if (msgsnd(msgid, &msg, MAX_MSG, 0) == -1) {
            printf("Error sending message.\n");
            exit(1);
        }
    }

    return 0;
}