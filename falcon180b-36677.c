//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 100

// Message queue key
#define MSG_KEY 12345

// Message structure
typedef struct {
    int type;
    char data[MAX_SIZE];
} msg_t;

// Function to create message queue
int create_queue(key_t key) {
    int msgid;
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(EXIT_FAILURE);
    }
    return msgid;
}

// Function to send message
int send_message(int msgid, int type, char* data) {
    msg_t msg;
    msg.type = type;
    strcpy(msg.data, data);
    if (msgsnd(msgid, &msg, strlen(data) + 1, 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Function to receive message
int receive_message(int msgid, msg_t* msg) {
    if (msgrcv(msgid, msg, MAX_SIZE, 0, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }
    return 0;
}

// Function to destroy message queue
int destroy_queue(int msgid) {
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int main() {
    int msgid;
    msg_t msg;

    // Create message queue
    msgid = create_queue(MSG_KEY);

    // Send message
    send_message(msgid, 1, "Hello world!");

    // Receive message
    receive_message(msgid, &msg);
    printf("Received message: %s\n", msg.data);

    // Destroy message queue
    destroy_queue(msgid);

    return 0;
}