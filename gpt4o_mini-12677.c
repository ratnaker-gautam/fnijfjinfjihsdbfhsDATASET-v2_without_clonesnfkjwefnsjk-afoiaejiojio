//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MESSAGE_SIZE 100

// Structure for message queue
struct msg_buffer {
    long msg_type;
    char message[MESSAGE_SIZE];
};

// Function for the sender process
void sender_function(int msgid) {
    struct msg_buffer msg;
    msg.msg_type = 1;

    for (int i = 0; i < 5; i++) {
        sprintf(msg.message, "Message %d from Sender", i + 1);
        msgsnd(msgid, &msg, sizeof(msg.message), 0);
        printf("Sent: %s\n", msg.message);
        sleep(1); // Delay for visibility
    }
}

// Function for the receiver process
void receiver_function(int msgid) {
    struct msg_buffer msg;
    for (int i = 0; i < 5; i++) {
        msgrcv(msgid, &msg, sizeof(msg.message), 0, 0);
        printf("Received: %s\n", msg.message);
    }
}

// Main function
int main() {
    key_t key;
    int msgid;

    // Generate a unique key
    key = ftok("progfile", 65);
    msgid = msgget(key, 0666 | IPC_CREAT);
    
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    // Fork the process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    // If child process
    if (pid == 0) {
        // Receiver
        receiver_function(msgid);
        msgctl(msgid, IPC_RMID, NULL); // Remove message queue
        exit(0);
    } else {
        // Parent process
        // Sender
        sender_function(msgid);
        // Wait for the child process to finish
        wait(NULL);
        // Clean up message queue
        msgctl(msgid, IPC_RMID, NULL);
        printf("Message queue removed and sender exiting.\n");
    }
    
    return 0;
}