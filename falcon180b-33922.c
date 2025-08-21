//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100
#define PROJ_ID 5678
#define QUEUE_KEY (PROJ_ID * 100 + 1)

// Message structure
typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

// Main function
int main(int argc, char *argv[]) {
    int msqid;
    key_t key = QUEUE_KEY;
    message msg;

    // Create message queue
    if ((msqid = msgget(key, IPC_CREAT | 0666)) == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Send message
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;
    if (msgsnd(msqid, &msg, MAX_SIZE, 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive message
    if (msgrcv(msqid, &msg, MAX_SIZE, 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    // Remove message queue
    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    return 0;
}