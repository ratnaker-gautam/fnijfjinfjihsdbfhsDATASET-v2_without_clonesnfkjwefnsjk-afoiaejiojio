//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define IPC_DEMO_KEY 123
#define MSG_SIZE 1024

struct msg_st {
    long m_type;
    char m_mtext[MSG_SIZE];
};

int main() {
    key_t key;
    int msg_id;
    struct msg_st msg;

    // Create a message queue
    key = ftok(IPC_DEMO_KEY, 0);
    if (key == -1) {
        perror("Error creating message queue");
        exit(1);
    }

    msg_id = msgget(key, IPC_CREAT);
    if (msg_id == -1) {
        perror("Error getting message queue ID");
        exit(1);
    }

    // Send a message
    msg.m_type = 1;
    strcpy(msg.m_mtext, "Hello, world!");
    if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1) {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message
    memset(&msg, 0, sizeof(msg));
    if (msgrcv(msg_id, &msg, sizeof(msg), 0, 0) == -1) {
        perror("Error receiving message");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", msg.m_mtext);

    // Destroy the message queue
    msgctl(msg_id, IPC_RMID, NULL);

    return 0;
}