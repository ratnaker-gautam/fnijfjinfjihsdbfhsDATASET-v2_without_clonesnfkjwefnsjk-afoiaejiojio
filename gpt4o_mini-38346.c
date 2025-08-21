//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define MSG_SIZE 256
#define PROJ_ID 'B'

struct msg_buffer {
    long msg_type;
    char msg_text[MSG_SIZE];
};

// Function to generate a unique key for Message Queue
key_t generate_key() {
    key_t key;
    key = ftok("msgqueue.c", PROJ_ID);
    if (key == -1) {
        perror("Failed to generate key");
        exit(1);
    }
    return key;
}

// Producer process function
void producer() {
    struct msg_buffer message;
    message.msg_type = 1; // Arbitrary message type

    int msgid = msgget(generate_key(), IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("Failed to create message queue");
        exit(1);
    }

    for (int i = 0; i < 5; i++) {
        snprintf(message.msg_text, MSG_SIZE, "Message %d from producer", i + 1);
        if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("Failed to send message");
            exit(1);
        }
        printf("Producer: Sent %s\n", message.msg_text);
        sleep(1); // Sleep for a while to simulate work
    }

    // Send an exit message
    strcpy(message.msg_text, "exit");
    msgsnd(msgid, &message, sizeof(message.msg_text), 0);
    printf("Producer: Sent exit message\n");
}

// Consumer process function
void consumer() {
    struct msg_buffer message;
    int msgid = msgget(generate_key(), 0666);
    if (msgid == -1) {
        perror("Failed to access message queue");
        exit(1);
    }

    while (1) {
        if (msgrcv(msgid, &message, sizeof(message.msg_text), 1, 0) == -1) {
            perror("Failed to receive message");
            exit(1);
        }
        
        if (strcmp(message.msg_text, "exit") == 0) {
            printf("Consumer: Exit message received. Exiting...\n");
            break;
        }

        printf("Consumer: Received %s\n", message.msg_text);
    }
}

// Main function
int main() {
    pid_t pid;

    // Create a child process
    pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // Child process - Consumer
        consumer();
    } else {
        // Parent process - Producer
        producer();
        wait(NULL); // Wait for child process to finish
        // Clean up message queue
        int msgid = msgget(generate_key(), 0666);
        if (msgid != -1) {
            msgctl(msgid, IPC_RMID, NULL); // Remove the message queue
            printf("Producer: Message queue removed\n");
        }
    }

    return 0;
}