//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define BUFFER_SIZE 100

// message queue data structure
typedef struct {
    long type;
    char text[BUFFER_SIZE];
} message_t;

// message queue key
key_t key;

// create a message queue
int create_queue() {
    int qid;
    key = ftok("/tmp", 65); // generate unique key
    if ((qid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        perror("msgget");
        exit(1);
    }
    return qid;
}

// send a message to the queue
int send_message(int qid, char* text) {
    message_t msg;
    msg.type = 1;
    strncpy(msg.text, text, BUFFER_SIZE);
    if (msgsnd(qid, &msg, strlen(text) + 1, 0) == -1) {
        perror("msgsnd");
        exit(1);
    }
    return 0;
}

// receive a message from the queue
int receive_message(int qid, char* text) {
    message_t msg;
    if (msgrcv(qid, &msg, BUFFER_SIZE, 1, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }
    strncpy(text, msg.text, BUFFER_SIZE);
    return 0;
}

// main function
int main() {
    int qid, status;
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE];

    // create a message queue
    qid = create_queue();

    // send a message to the queue
    send_message(qid, "Hello, world!");

    // receive a message from the queue
    receive_message(qid, output);
    printf("Received message: %s\n", output);

    return 0;
}