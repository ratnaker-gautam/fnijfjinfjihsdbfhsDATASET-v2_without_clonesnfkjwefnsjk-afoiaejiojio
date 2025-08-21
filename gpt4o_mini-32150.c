//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <errno.h>

#define MAX_TEXT 512
#define IPC_KEY 1234

struct message {
    long message_type;
    char text[MAX_TEXT];
};

// Function to send a message
void send_message(int msgid, const char *text) {
    struct message msg;
    msg.message_type = 1; // Message type
    strncpy(msg.text, text, MAX_TEXT);
    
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
    key_t key = IPC_KEY;
    int msgid;

    // Create message queue
    msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Fork to create a child process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        const char *messages[] = {
            "Hello from child!",
            "How are you?",
            "Goodbye!"
        };

        for (int i = 0; i < 3; i++) {
            send_message(msgid, messages[i]);
            sleep(1); // Sleep for a second between messages
        }
    } else {
        // Parent process
        sleep(1); // Ensure the child starts sending messages first

        for (int i = 0; i < 3; i++) {
            receive_message(msgid);
            sleep(1); // Sleep for a second between receiving messages
        }

        // Clean up the message queue
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl failed");
            exit(EXIT_FAILURE);
        }
        printf("Message queue deleted.\n");
    }

    return 0;
}