//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>

#define MAX_TEXT 512

// Structure to hold the message
struct message {
    long msg_type;
    char msg_text[MAX_TEXT];
};

// Function to handle the termination signal
void handle_sigint(int sig) {
    printf("\nTerminating the inter-process communication demo...\n");
    exit(0);
}

int main() {
    int msgid;
    struct message msg;
    key_t key = 1234; // Unique key for communication
    int running = 1;

    // Setup signal handling for graceful termination
    signal(SIGINT, handle_sigint);

    // Create message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(1);
    }

    printf("Message Queue Created! Waiting for messages...\n");

    // Infinite loop to receive messages
    while (running) {
        // Wait for a message
        if (msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, 0) == -1) {
            perror("msgrcv failed");
            exit(1);
        }

        printf("Received: %s\n", msg.msg_text);

        // Check for the exit command
        if (strcmp(msg.msg_text, "exit") == 0) {
            running = 0; // Break the loop
        } else {
            // Process the received message (echoing in this case)
            printf("Echoing: %s\n", msg.msg_text);
            msg.msg_type = 2; // Setting the message type to 2 for response
            strcpy(msg.msg_text, "Processed message");
            msgsnd(msgid, &msg, sizeof(msg.msg_text), 0);
        }
    }

    // Clean up and remove the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
        exit(1);
    }

    printf("Message Queue removed. Exiting gracefully.\n");
    return 0;
}