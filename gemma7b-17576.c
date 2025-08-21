//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <unistd.h>

#define IPC_KEY 1234
#define MSG_SIZE 1024

struct my_msg {
    long mtype;
    char data[MSG_SIZE];
};

int main() {
    key_t key;
    int msg_id;
    struct my_msg msg;

    // Create a message queue
    key = ftok(IPC_KEY, 0);
    if (key == -1) {
        perror("Error creating message queue");
        return 1;
    }

    msg_id = msgget(key, IPC_CREAT);
    if (msg_id == -1) {
        perror("Error getting message queue identifier");
        return 1;
    }

    // Send a message
    msg.mtype = 1;
    strcpy(msg.data, "Hello, world!");
    if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1) {
        perror("Error sending message");
        return 1;
    }

    // Receive a message
    memset(&msg, 0, sizeof(msg));
    if (msgrcv(msg_id, &msg, sizeof(msg), 0, 0) == -1) {
        perror("Error receiving message");
        return 1;
    }

    // Print the message
    printf("Received message: %s\n", msg.data);

    // Destroy the message queue
    msgctl(msg_id, IPC_RMID, NULL);

    return 0;
}