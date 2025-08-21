//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_MSG_SIZE 100

// Message structure for communication
typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message;

// Function prototypes
int create_queue(key_t key);
int send_message(int qid, int msg_type, char *msg);
int receive_message(int qid, message *msg);

int main() {
    key_t key = 12345;
    int qid = create_queue(key);

    if (qid == -1) {
        printf("Queue creation failed\n");
        exit(1);
    }

    char msg1[] = "Hello, world!";
    int msg_type1 = 1;
    send_message(qid, msg_type1, msg1);

    char msg2[] = "How are you?";
    int msg_type2 = 2;
    send_message(qid, msg_type2, msg2);

    message msg_received;
    while (TRUE) {
        if (receive_message(qid, &msg_received) == -1) {
            printf("Error receiving message\n");
            exit(1);
        }

        printf("Received message type %d: %s\n", msg_received.mtype, msg_received.mtext);

        if (msg_received.mtype == 2) {
            break;
        }
    }

    close(qid);
    return 0;
}

int create_queue(key_t key) {
    int qid = msgget(key, 0666|IPC_CREAT);
    if (qid == -1) {
        return -1;
    }

    return qid;
}

int send_message(int qid, int msg_type, char *msg) {
    message msg_to_send;
    msg_to_send.mtype = msg_type;
    strncpy(msg_to_send.mtext, msg, MAX_MSG_SIZE);

    int result = msgsnd(qid, &msg_to_send, strlen(msg), 0);

    if (result == -1) {
        return -1;
    }

    return 0;
}

int receive_message(int qid, message *msg) {
    int result = msgrcv(qid, msg, MAX_MSG_SIZE, msg->mtype, 0);

    if (result == -1) {
        return -1;
    }

    return 0;
}