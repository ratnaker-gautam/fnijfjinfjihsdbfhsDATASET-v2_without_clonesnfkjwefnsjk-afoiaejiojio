//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message_t;

int main() {
    int msgid;
    key_t key = ftok(".", 65);
    msgid = msgget(key, IPC_CREAT | 0666);

    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    char *message = "Hello, world!";
    send_message(msgid, message);

    char buffer[MAX_SIZE];
    receive_message(msgid, buffer);

    printf("Received message: %s\n", buffer);

    return 0;
}

void send_message(int msgid, char *message) {
    message_t msg;
    memset(&msg, 0, sizeof(message_t));
    strncpy(msg.mtext, message, MAX_SIZE);
    msg.mtype = 1;

    if (msgsnd(msgid, &msg, strlen(message), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }
}

void receive_message(int msgid, char *buffer) {
    message_t msg;
    memset(&msg, 0, sizeof(message_t));

    if (msgrcv(msgid, &msg, MAX_SIZE, 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    strncpy(buffer, msg.mtext, MAX_SIZE);
}