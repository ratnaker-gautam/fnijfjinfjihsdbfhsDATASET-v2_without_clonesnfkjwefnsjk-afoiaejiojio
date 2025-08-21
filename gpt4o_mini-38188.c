//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_TEXT 512

// Message structure
struct message {
    long msg_type;
    char msg_text[MAX_TEXT];
};

// Function to produce messages
void producer(int msgid) {
    for (int i = 1; i <= 5; i++) {
        struct message msg;
        msg.msg_type = 1; // Setting message type
        snprintf(msg.msg_text, sizeof(msg.msg_text), "Message %d from Producer", i);
        msgsnd(msgid, &msg, sizeof(msg.msg_text), 0); // Send message
        printf("Producer sent: %s\n", msg.msg_text);
        sleep(1); // Sleeping to simulate production time
    }

    // Send an end signal
    struct message end_msg;
    end_msg.msg_type = 1;
    strcpy(end_msg.msg_text, "END");
    msgsnd(msgid, &end_msg, sizeof(end_msg.msg_text), 0); // Send end signal
}

// Function to consume messages
void consumer(int msgid) {
    struct message msg;
    while (1) {
        msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, 0); // Receive message
        if (strcmp(msg.msg_text, "END") == 0) {
            printf("Consumer received END signal. Exiting...\n");
            break; // Exit loop if END signal received
        }
        printf("Consumer received: %s\n", msg.msg_text);
        sleep(2); // Sleeping to simulate consumption time
    }
}

int main() {
    key_t key = ftok("message_queue", 65); // Generate unique key
    int msgid = msgget(key, 0666 | IPC_CREAT); // Create message queue

    if (msgid == -1) {
        perror("Failed to create message queue");
        exit(1);
    }

    printf("Message Queue created with ID: %d\n", msgid);

    // Fork process to create producer and consumer
    pid_t pid = fork();

    if (pid == 0) {
        // Child process (Consumer)
        consumer(msgid);
    } else if (pid > 0) {
        // Parent process (Producer)
        producer(msgid);
        wait(NULL); // Wait for the consumer to finish
        // Cleanup
        msgctl(msgid, IPC_RMID, NULL); // Remove message queue
        printf("Message Queue removed\n");
    } else {
        perror("Failed to fork process");
        exit(1);
    }

    return 0;
}