//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_TEXT 100
#define MESSAGE_QUEUE_KEY 1234

// Message structure for inter-process communication
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function prototypes
void sender_process(int msgid);
void receiver_process(int msgid);

int main() {
    int msgid;
    // Create a message queue
    msgid = msgget(MESSAGE_QUEUE_KEY, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("Failed to create message queue");
        exit(EXIT_FAILURE);
    }

    // Fork to create sender and receiver processes
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process: receiver
        receiver_process(msgid);
    } else {
        // Parent process: sender
        sender_process(msgid);
        wait(NULL); // Wait for the child process to finish
    }

    // Destroy the message queue
    msgctl(msgid, IPC_RMID, NULL);

    return EXIT_SUCCESS;
}

void sender_process(int msgid) {
    struct message msg;

    // Prepare and send messages
    for (int i = 0; i < 5; i++) {
        msg.msg_type = 1; // Message type
        snprintf(msg.text, MAX_TEXT, "Hello from Sender! Message %d", i + 1);
        
        if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
            perror("Failed to send message");
            exit(EXIT_FAILURE);
        }
        printf("Sender: %s\n", msg.text);
        sleep(1); // Sleep for a while before sending next
    }

    // Indicate end of messages
    msg.msg_type = 1;
    strcpy(msg.text, "END");
    msgsnd(msgid, &msg, sizeof(msg.text), 0);
    printf("Sender: Sent termination message.\n");
}

void receiver_process(int msgid) {
    struct message msg;

    while (1) {
        // Receive messages
        if (msgrcv(msgid, &msg, sizeof(msg.text), 1, 0) == -1) {
            perror("Failed to receive message");
            exit(EXIT_FAILURE);
        }
        
        if (strcmp(msg.text, "END") == 0) {
            printf("Receiver: Received termination message. Exiting...\n");
            break;
        }
        
        printf("Receiver: %s\n", msg.text);
    }
}