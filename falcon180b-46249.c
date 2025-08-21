//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 100

typedef struct msg_buf {
    long msg_type;
    char msg_text[MAX_MSG_SIZE];
} msg_buf_t;

// Message queue key
key_t msg_key;

// Message queue ID
int msg_id;

// Function to create message queue
void create_queue() {
    msg_key = ftok("/tmp", 65);
    msg_id = msgget(msg_key, 0666 | IPC_CREAT);

    if (msg_id == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }
}

// Function to send message
void send_message(int msg_id, long msg_type, char* msg_text) {
    msg_buf_t msg;

    msg.msg_type = msg_type;
    strcpy(msg.msg_text, msg_text);

    if (msgsnd(msg_id, &msg, sizeof(msg_buf_t), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }
}

// Function to receive message
void receive_message(int msg_id) {
    msg_buf_t msg;
    ssize_t msg_size;

    msg_size = msgrcv(msg_id, &msg, sizeof(msg_buf_t), 0, 0);

    if (msg_size == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message type: %ld, text: %s\n", msg.msg_type, msg.msg_text);
}

int main() {
    create_queue();

    send_message(msg_id, 1, "Hello, world!");
    receive_message(msg_id);

    msgctl(msg_id, IPC_RMID, NULL);

    return 0;
}