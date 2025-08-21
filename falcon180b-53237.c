//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_MSG_SIZE 100

// Define the message structure
typedef struct {
    long mtype;
    char mtext[MAX_MSG_SIZE];
} message_t;

// Create the message queue with the specified key
int create_queue(key_t key) {
    int msgid;
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }
    return msgid;
}

// Send a message to the specified message queue
int send_message(int msgid, int msgtype, char* msg) {
    message_t message;
    strcpy(message.mtext, msg);
    message.mtype = msgtype;
    if (msgsnd(msgid, &message, strlen(message.mtext) + sizeof(message.mtype), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }
    return TRUE;
}

// Receive a message from the specified message queue
int receive_message(int msgid, int* msgtype, char* msg) {
    message_t message;
    int msgsize;
    if (msgrcv(msgid, &message, sizeof(message), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }
    *msgtype = message.mtype;
    strcpy(msg, message.mtext);
    return TRUE;
}

// Main function
int main(int argc, char** argv) {
    key_t key = ftok(".", 65);
    int msgid = create_queue(key);
    char buffer[MAX_MSG_SIZE];
    int msgtype;
    while (TRUE) {
        if (receive_message(msgid, &msgtype, buffer)) {
            printf("Received message: %s\n", buffer);
            if (msgtype == 1) {
                printf("Exiting...\n");
                break;
            }
        }
    }
    return 0;
}