//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Message queue data structure
typedef struct {
    long mtype;
    char mtext[100];
} message_t;

// Message queue key
#define KEY 1234

int main() {

    // Create a message queue
    int msg_id = msgget(KEY, 0666 | IPC_CREAT);

    if (msg_id == -1) {
        printf("Error creating message queue\n");
        exit(1);
    }

    // Fork a child process
    int pid = fork();

    if (pid == -1) {
        printf("Error forking child process\n");
        exit(1);
    } else if (pid == 0) {
        // Child process
        message_t msg;
        msg.mtype = 1;
        strcpy(msg.mtext, "Hello from child process");

        // Send message to parent process
        msgsnd(msg_id, &msg, sizeof(message_t), 0);

        printf("Child process sent message to parent process\n");
        exit(0);
    } else {
        // Parent process
        message_t msg;

        // Receive message from child process
        msgrcv(msg_id, &msg, sizeof(message_t), 1, 0);

        printf("Parent process received message from child process: %s\n", msg.mtext);

        exit(0);
    }

    return 0;
}