//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MAX_TEXT 512

// Define the message structure
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to send a message
void send_message(int msgid, char *message_text) {
    struct message msg;
    msg.msg_type = 1; // we can use different types if needed
    strncpy(msg.text, message_text, MAX_TEXT);
    
    if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
        perror("msgsnd failed");
        exit(EXIT_FAILURE);
    }
    printf("Sent: %s\n", msg.text);
}

// Function to receive a message
void receive_message(int msgid) {
    struct message msg;
    
    if (msgrcv(msgid, &msg, sizeof(msg.text), 1, 0) == -1) {
        perror("msgrcv failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Received: %s\n", msg.text);
}

int main() {
    key_t key;
    int msgid;

    // Create a unique key
    key = ftok("progfile", 65);
    if (key == -1) {
        perror("ftok failed");
        exit(EXIT_FAILURE);
    }

    // Create a message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Create a simple CLI interface
    char input[MAX_TEXT];
    printf("Interprocess Communication Example with Message Queues\n");
    
    while(1) {
        printf("Enter a message to send (or type 'exit' to end): ");
        fgets(input, MAX_TEXT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting...\n");
            break;
        }

        send_message(msgid, input);
        receive_message(msgid);
    }

    // Clean up: remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}