//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: expert-level
// Interprocess communication (IPC) example program
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Struct for message queue
struct msgbuf {
    long mtype;
    char mtext[100];
};

// Global variables
int msgqid;
key_t key;
struct msgbuf msg;

int main() {
    // Create message queue
    key = ftok("progfile", 65);
    msgqid = msgget(key, 0666 | IPC_CREAT);

    // Parent process
    if (fork() == 0) {
        // Set message type and message text
        msg.mtype = 1;
        strcpy(msg.mtext, "Hello from parent");

        // Send message
        msgsnd(msgqid, &msg, sizeof(msg), 0);

        // Wait for child process to receive message
        wait(NULL);
    }

    // Child process
    if (fork() == 0) {
        // Receive message
        msgrcv(msgqid, &msg, sizeof(msg), 1, 0);

        // Print message
        printf("%s\n", msg.mtext);

        // Send acknowledgement message
        msg.mtype = 2;
        strcpy(msg.mtext, "Received message");
        msgsnd(msgqid, &msg, sizeof(msg), 0);
    }

    // Wait for both processes to finish
    wait(NULL);
    wait(NULL);

    // Clean up message queue
    msgctl(msgqid, IPC_RMID, NULL);

    return 0;
}