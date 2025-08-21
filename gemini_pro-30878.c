//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <math.h>

#define MSG_TYPE 1

typedef struct {
    long msg_type;
    double value;
} message;

int main() {
    int msqid;
    key_t key;
    message msg;

    // Generate a unique key for the message queue
    key = ftok("progfile", 'a');
    if (key < 0) {
        perror("ftok");
        exit(1);
    }

    // Create or obtain a message queue
    msqid = msgget(key, IPC_CREAT | 0666);
    if (msqid < 0) {
        perror("msgget");
        exit(1);
    }

    // Generate a random value and send it to the message queue
    msg.msg_type = MSG_TYPE;
    msg.value = sqrt(rand() % 1000);
    if (msgsnd(msqid, &msg, sizeof(message) - sizeof(long), 0) < 0) {
        perror("msgsnd");
        exit(1);
    }

    // Receive and display the value from the message queue
    if (msgrcv(msqid, &msg, sizeof(message) - sizeof(long), MSG_TYPE, 0) < 0) {
        perror("msgrcv");
        exit(1);
    }
    printf("Value received from message queue: %f\n", msg.value);

    // Destroy the message queue
    if (msgctl(msqid, IPC_RMID, NULL) < 0) {
        perror("msgctl");
        exit(1);
    }

    return 0;
}