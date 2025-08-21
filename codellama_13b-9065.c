//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: curious
// IPC.c
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

// Structure for message
struct message {
    long mtype;
    char mtext[BUFSIZ];
};

int main() {
    // Create message queue
    int msqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    // Create message
    struct message msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, world!");

    // Send message
    if (msgsnd(msqid, &msg, sizeof(msg), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Receive message
    struct message recv_msg;
    if (msgrcv(msqid, &recv_msg, sizeof(recv_msg), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    // Print message
    printf("Received message: %s\n", recv_msg.mtext);

    // Delete message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}