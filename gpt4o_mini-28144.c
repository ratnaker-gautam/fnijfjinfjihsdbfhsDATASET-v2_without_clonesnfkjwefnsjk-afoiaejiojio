//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MAX_TEXT 100

// Message structure
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to send a message
void send_message(int msgid, const char *text) {
    struct message msg;
    msg.msg_type = 1; // Set message type to 1
    strncpy(msg.text, text, MAX_TEXT);
    if (msgsnd(msgid, &msg, sizeof(msg.text), 0) < 0) {
        perror("Message send failed");
        exit(EXIT_FAILURE);
    }
    printf("Sent message: %s\n", text);
}

// Function to receive a message
void receive_message(int msgid) {
    struct message msg;
    if (msgrcv(msgid, &msg, sizeof(msg.text), 0, 0) < 0) {
        perror("Message receive failed");
        exit(EXIT_FAILURE);
    }
    printf("Received message: %s\n", msg.text);
}

int main() {
    // Create a message queue
    key_t key = ftok("msgqueue", 65);
    if (key == -1) {
        perror("ftok failed");
        exit(EXIT_FAILURE);
    }

    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Fork a child process to send messages
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process: Sender
        char *messages[] = {
            "Hello from sender!",
            "This is a second message.",
            "Interprocess communication is fun!",
            "Goodbye from sender!"
        };

        for (int i = 0; i < 4; i++) {
            sleep(1); // Sleep for a second
            send_message(msgid, messages[i]);
        }
        exit(0); // Exit the child process
    } else {
        // Parent process: Receiver
        for (int i = 0; i < 4; i++) {
            receive_message(msgid);
        }

        // Cleanup: Delete the message queue
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl failed");
            exit(EXIT_FAILURE);
        }
        printf("Message queue deleted.\n");
        
        // Wait for child process to complete
        wait(NULL);
    }

    return 0;
}