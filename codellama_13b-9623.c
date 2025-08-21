//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: careful
/*
 * IPC_Example.c
 *
 *  Created on: May 15, 2022
 *      Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_KEY 1234
#define MSG_SIZE 1024

int main()
{
    int msg_id;
    struct msgbuf {
        long mtype;
        char mtext[MSG_SIZE];
    } msg;

    // Create a message queue
    msg_id = msgget(MSG_KEY, IPC_CREAT | 0666);
    if (msg_id == -1) {
        perror("msgget");
        exit(1);
    }

    // Send a message
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello, World!");
    if (msgsnd(msg_id, &msg, sizeof(msg), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }

    // Receive a message
    if (msgrcv(msg_id, &msg, sizeof(msg), 0, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    // Destroy the message queue
    if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}