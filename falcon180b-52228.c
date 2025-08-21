//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 100

// Struct for message queue
typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

// Function prototypes
int create_queue(key_t key);
int delete_queue(int qid);
int send_message(int qid, int msg_type, char *msg_text);
int receive_message(int qid, message *msg_buf);

int main() {
    key_t key = ftok(".", 'a'); // Create unique key
    int qid = create_queue(key); // Create message queue

    if (qid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    char msg_text[MAX_SIZE] = "Hello, World!";
    int msg_type = 1;

    if (send_message(qid, msg_type, msg_text) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    message msg_buf;
    if (receive_message(qid, &msg_buf) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg_buf.mtext);

    delete_queue(qid); // Delete message queue

    return 0;
}

// Function to create message queue
int create_queue(key_t key) {
    int qid = msgget(key, IPC_CREAT | 0666);
    return qid;
}

// Function to delete message queue
int delete_queue(int qid) {
    return msgctl(qid, IPC_RMID, NULL);
}

// Function to send message
int send_message(int qid, int msg_type, char *msg_text) {
    message msg;
    msg.mtype = msg_type;
    strcpy(msg.mtext, msg_text);

    return msgsnd(qid, &msg, strlen(msg.mtext) + 1, 0);
}

// Function to receive message
int receive_message(int qid, message *msg_buf) {
    return msgrcv(qid, msg_buf, MAX_SIZE, 0, 0);
}