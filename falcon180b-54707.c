//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 1024
#define MSG_QUEUE_KEY 1234
#define MSG_TYPE_REQUEST 1
#define MSG_TYPE_RESPONSE 2

typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message_t;

int main(int argc, char *argv[]) {
    int msgid;
    key_t key = MSG_QUEUE_KEY;
    int msqid;
    message_t msg;
    char buffer[MAX_MSG_SIZE];

    // Create message queue
    if ((msqid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Message queue created with ID: %d\n", msqid);

    // Send request message
    strcpy(msg.mtext, "Request message");
    msg.mtype = MSG_TYPE_REQUEST;
    if (msgsnd(msqid, &msg, MAX_MSG_SIZE, 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Receive response message
    if (msgrcv(msqid, &msg, MAX_MSG_SIZE, MSG_TYPE_RESPONSE, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    printf("Received response message: %s\n", msg.mtext);

    return 0;
}