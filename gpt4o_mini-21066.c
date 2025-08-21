//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_TEXT 512
#define MESSAGE_QUEUE_KEY 1234

typedef struct msg {
    long msg_type;
    char msg_text[MAX_TEXT];
} message_t;

void sender(int queue_id) {
    message_t message;
    message.msg_type = 1; // Message type can be any positive integer

    while (1) {
        printf("Enter a message to send (or type 'exit' to quit): ");
        fgets(message.msg_text, MAX_TEXT, stdin);
        
        // Remove the newline character
        message.msg_text[strcspn(message.msg_text, "\n")] = 0;

        if (strcmp(message.msg_text, "exit") == 0) {
            // Send exit message to receiver
            strcpy(message.msg_text, "exit");
            msgsnd(queue_id, &message, sizeof(message.msg_text), 0);
            break;
        }

        // Send message to the message queue
        if (msgsnd(queue_id, &message, sizeof(message.msg_text), 0) < 0) {
            perror("msgsnd failed");
        } else {
            printf("Message sent: %s\n", message.msg_text);
        }
    }
}

void receiver(int queue_id) {
    message_t message;

    while (1) {
        // Receive message from the message queue
        if (msgrcv(queue_id, &message, sizeof(message.msg_text), 0, 0) < 0) {
            perror("msgrcv failed");
            exit(EXIT_FAILURE);
        }

        // Check for exit command
        if (strcmp(message.msg_text, "exit") == 0) {
            printf("Receiver exiting...\n");
            break;
        }

        printf("Received message: %s\n", message.msg_text);
    }
}

int main() {
    int queue_id;

    // Create message queue
    if ((queue_id = msgget(MESSAGE_QUEUE_KEY, IPC_CREAT | 0666)) < 0) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process acts as receiver
        receiver(queue_id);
    } else {
        // Parent process acts as sender
        sender(queue_id);
        
        // Wait for child to finish
        wait(NULL);

        // Remove the message queue
        if (msgctl(queue_id, IPC_RMID, NULL) < 0) {
            perror("msgctl failed");
        }
    }

    return 0;
}