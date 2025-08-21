//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MAX_TEXT 100

// Structure for message queuing
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

void sendMessage(int msgid) {
    struct message msg;
    msg.msg_type = 1; // Set message type to 1

    while (1) {
        printf("Enter a message to send (type 'exit' to quit): ");
        fgets(msg.text, MAX_TEXT, stdin);

        // Remove the newline character from fgets
        msg.text[strcspn(msg.text, "\n")] = 0;

        if (strcmp(msg.text, "exit") == 0) {
            break;
        }

        // Sending message to the queue
        if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
            perror("msgsnd failed");
            exit(1);
        }
        printf("Message sent: %s\n", msg.text);
    }
}

void receiveMessage(int msgid) {
    struct message msg;

    while (1) {
        // Receiving message from the queue
        if (msgrcv(msgid, &msg, sizeof(msg.text), 0, 0) == -1) {
            perror("msgrcv failed");
            exit(1);
        }
        
        printf("Message received: %s\n", msg.text);

        if (strcmp(msg.text, "exit") == 0) {
            printf("Exiting receiver...\n");
            break;
        }
    }
}

int main() {
    // Generate a unique key for the message queue
    key_t key = ftok("progfile", 65);
    if (key == -1) {
        perror("ftok failed");
        return 1;
    }

    // Create a message queue and get its ID
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        return 1;
    }

    printf("Message Queue created with ID: %d\n", msgid);

    if (fork() == 0) {
        // Child process for the receiver
        receiveMessage(msgid);
    } else {
        // Parent process for the sender
        sendMessage(msgid);
    }

    // Wait for child process to finish
    wait(NULL);

    // Destroy the message queue
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
        return 1;
    }

    printf("Message Queue destroyed\n");

    return 0;
}