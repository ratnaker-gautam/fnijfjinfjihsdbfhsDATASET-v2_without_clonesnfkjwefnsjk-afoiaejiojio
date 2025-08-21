//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 1024

// Message structure
typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

// Function prototypes
int create_queue(key_t key);
int destroy_queue(int qid);
int send_message(int qid, long type, char *text);
int receive_message(int qid, message *msg);

int main() {
    int qid;
    key_t key = ftok(".", 'a');

    // Create a new message queue
    qid = create_queue(key);
    if (qid == -1) {
        printf("Error creating message queue.\n");
        return 1;
    }

    // Send a message to the queue
    char text[] = "Hello, world!";
    send_message(qid, 1, text);

    // Receive the message from the queue
    message msg;
    receive_message(qid, &msg);
    printf("Received message: %s\n", msg.mtext);

    // Destroy the message queue
    destroy_queue(qid);

    return 0;
}

int create_queue(key_t key) {
    int qid;
    qid = msgget(key, IPC_CREAT | 0666);
    if (qid == -1) {
        perror("msgget");
        return -1;
    }
    return qid;
}

int destroy_queue(int qid) {
    if (msgctl(qid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        return -1;
    }
    return 0;
}

int send_message(int qid, long type, char *text) {
    message msg;
    msg.mtype = type;
    strncpy(msg.mtext, text, MAX_SIZE);
    if (msgsnd(qid, &msg, strlen(text) + 1, 0) == -1) {
        perror("msgsnd");
        return -1;
    }
    return 0;
}

int receive_message(int qid, message *msg) {
    if (msgrcv(qid, msg, MAX_SIZE, 0, 0) == -1) {
        perror("msgrcv");
        return -1;
    }
    return 0;
}