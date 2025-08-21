//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1024

// Message structure
typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message_t;

// Function prototypes
int create_queue(key_t key);
int open_queue(key_t key);
int send_message(int qid, message_t *msg);
int receive_message(int qid, message_t *msg);

int main() {
    key_t key = 12345;
    int qid1 = create_queue(key);
    int qid2 = open_queue(key);

    char *message = "Hello, World!";
    message_t msg;
    msg.mtype = 1;
    strncpy(msg.mtext, message, MAX_SIZE);

    send_message(qid1, &msg);
    receive_message(qid2, &msg);

    printf("Received message: %s\n", msg.mtext);

    return 0;
}

int create_queue(key_t key) {
    int qid;
    key_t qkey = ftok(".", 'a');

    qid = msgget(qkey, IPC_CREAT | 0666);

    if (qid == -1) {
        perror("msgget");
        exit(1);
    }

    return qid;
}

int open_queue(key_t key) {
    int qid;

    qid = msgget(key, 0666);

    if (qid == -1) {
        perror("msgget");
        exit(1);
    }

    return qid;
}

int send_message(int qid, message_t *msg) {
    int result;

    result = msgsnd(qid, msg, strlen(msg->mtext), 0);

    if (result == -1) {
        perror("msgsnd");
        exit(1);
    }

    return result;
}

int receive_message(int qid, message_t *msg) {
    int result;

    result = msgrcv(qid, msg, MAX_SIZE, 1, 0);

    if (result == -1) {
        perror("msgrcv");
        exit(1);
    }

    return result;
}