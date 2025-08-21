//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    key_t key;
    int shmid, msgid;
    message msg;

    // Generate a unique key
    key = ftok(".", 65);

    // Create shared memory segment
    shmid = shmget(key, sizeof(message), IPC_CREAT | 0666);
    if (shmid == -1) {
        printf("Error creating shared memory segment\n");
        exit(1);
    }

    // Attach shared memory segment
    msgid = msgget(key, 0666);
    if (msgid == -1) {
        printf("Error attaching to message queue\n");
        exit(1);
    }

    // Send message to shared memory
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    if (msgsnd(msgid, &msg, MAX_SIZE, 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive message from shared memory
    if (msgrcv(msgid, &msg, MAX_SIZE, 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    } else {
        printf("Received message: %s\n", msg.mtext);
    }

    // Detach from shared memory segment
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error detaching from message queue\n");
        exit(1);
    }

    return 0;
}