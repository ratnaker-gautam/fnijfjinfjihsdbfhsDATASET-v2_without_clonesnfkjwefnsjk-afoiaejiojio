//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_SIZE 100

typedef struct {
    long mtype;
    char mtext[MAX_SIZE];
} message;

int main() {
    int msgid;
    key_t key;
    message msg;
    int fd;

    // Create a key
    key = ftok("/tmp", 65);

    // Get a unique message queue identifier
    msgid = msgget(key, 0666 | IPC_CREAT);

    if (msgid == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Open the message queue for reading and writing
    fd = open("/tmp/myfifo", O_RDWR);

    if (fd == -1) {
        printf("Error opening FIFO\n");
        exit(1);
    }

    // Send a message to the message queue
    strcpy(msg.mtext, "Hello, world!");
    msg.mtype = 1;

    if (msgsnd(msgid, &msg, strlen(msg.mtext), 0) == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // Receive a message from the message queue
    if (msgrcv(msgid, &msg, MAX_SIZE, 1, 0) == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Received message: %s\n", msg.mtext);

    // Close the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        printf("Error removing message queue\n");
        exit(1);
    }

    if (close(fd) == -1) {
        printf("Error closing FIFO\n");
        exit(1);
    }

    return 0;
}