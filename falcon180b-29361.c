//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 1000

// Message structure
typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

// Function to create a message queue
int createQueue(int key) {
    int msgid;
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        printf("Error in creating message queue\n");
        exit(1);
    }
    return msgid;
}

// Function to send a message
void sendMessage(int msgid, int type, char *text) {
    message msg;
    msg.mtype = type;
    strcpy(msg.mtext, text);
    if (msgsnd(msgid, &msg, strlen(text), 0) == -1) {
        printf("Error in sending message\n");
        exit(1);
    }
}

// Function to receive a message
void receiveMessage(int msgid, message *msg) {
    int ret;
    ret = msgrcv(msgid, msg, MAX_SIZE, 0, 0);
    if (ret == -1) {
        printf("Error in receiving message\n");
        exit(1);
    }
}

int main() {
    int msgid;
    char input[MAX_SIZE];
    message msg;

    msgid = createQueue(1234);

    while (1) {
        printf("Enter message: ");
        fgets(input, MAX_SIZE, stdin);
        sendMessage(msgid, 1, input);
        receiveMessage(msgid, &msg);
        printf("Received message: %s\n", msg.mtext);
    }

    return 0;
}