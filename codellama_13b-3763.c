//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: expert-level
// IPC.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Structure for message queue
struct message_buf {
    long mtype;
    char mtext[BUFSIZ];
};

int main(int argc, char **argv) {
    // Create a message queue
    key_t key = ftok("path/to/key", 'a');
    int msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Send a message
    struct message_buf msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");
    if (msgsnd(msgid, &msg, sizeof(msg), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Receive a message
    struct message_buf msg_rcv;
    if (msgrcv(msgid, &msg_rcv, sizeof(msg_rcv), 1, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", msg_rcv.mtext);

    // Remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}