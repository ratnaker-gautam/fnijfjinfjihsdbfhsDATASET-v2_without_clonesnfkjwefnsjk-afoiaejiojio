//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/stat.h>

#define MAX_TEXT 512

// Message structure for message queue
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function prototypes
void producer();
void consumer();

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child process - Consumer
        consumer();
    } else {
        // Parent process - Producer
        producer();
        wait(NULL); // Wait for the child process to finish
    }

    return 0;
}

// Producer function
void producer() {
    int msgid;
    struct message msg;
    key_t key = ftok("msg_queue", 65);
    
    // Create message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < 5; i++) {
        msg.msg_type = 1; // Message type
        snprintf(msg.text, sizeof(msg.text), "Message %d from Producer", i + 1);
        // Send message
        if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
            perror("msgsnd failed");
            exit(EXIT_FAILURE);
        }
        printf("Producer: Sent: %s\n", msg.text);
        sleep(1); // Simulate some work
    }

    // Send end message
    msg.msg_type = 1;
    snprintf(msg.text, sizeof(msg.text), "END");
    msgsnd(msgid, &msg, sizeof(msg.text), 0);
    printf("Producer: Sent: %s\n", msg.text);

    // Destroy message queue
    msgctl(msgid, IPC_RMID, NULL);
}

// Consumer function
void consumer() {
    int msgid;
    struct message msg;
    key_t key = ftok("msg_queue", 65);

    // Access the message queue
    msgid = msgget(key, 0666);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Receive message
        if (msgrcv(msgid, &msg, sizeof(msg.text), 1, 0) == -1) {
            perror("msgrcv failed");
            exit(EXIT_FAILURE);
        }

        // Check for end message
        if (strcmp(msg.text, "END") == 0) {
            printf("Consumer: Received END. Exiting...\n");
            break;
        }

        printf("Consumer: Received: %s\n", msg.text);
    }
}