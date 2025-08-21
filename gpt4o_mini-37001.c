//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define MAX_MSG_LENGTH 256
#define QUEUE_KEY 1234
#define NUM_PRODUCERS 3
#define NUM_MESSAGES 5

typedef struct message {
    long msg_type;
    char msg_text[MAX_MSG_LENGTH];
} message_t;

void producer(int producer_id) {
    int msgid;
    message_t msg;
    char msg_content[MAX_MSG_LENGTH];

    // Create message queue
    msgid = msgget(QUEUE_KEY, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(1);
    }

    printf("Producer %d started.\n", producer_id);

    for (int i = 0; i < NUM_MESSAGES; ++i) {
        snprintf(msg_content, MAX_MSG_LENGTH, "Message %d from Producer %d", i + 1, producer_id);
        msg.msg_type = 1; // All messages go to the same type
        strncpy(msg.msg_text, msg_content, MAX_MSG_LENGTH);
        
        if (msgsnd(msgid, &msg, sizeof(msg.msg_text), 0) == -1) {
            perror("msgsnd failed");
            exit(1);
        }

        printf("Producer %d sent: %s\n", producer_id, msg.msg_text);
        sleep(rand() % 3); // Random sleep time
    }
    // Send termination signal
    msg.msg_type = 1;
    strncpy(msg.msg_text, "END", MAX_MSG_LENGTH);
    msgsnd(msgid, &msg, sizeof(msg.msg_text), 0);
}

void consumer() {
    int msgid;
    message_t msg;

    // Create or get message queue
    msgid = msgget(QUEUE_KEY, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(1);
    }

    printf("Consumer started.\n");

    while (true) {
        if (msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, 0) == -1) {
            perror("msgrcv failed");
            exit(1);
        }

        if (strncmp(msg.msg_text, "END", 3) == 0) {
            printf("Consumer received END signal. Exiting...\n");
            break;
        }

        printf("Consumer received: %s\n", msg.msg_text);
    }

    // Clean up message queue
    msgctl(msgid, IPC_RMID, NULL);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Fork producers
    for (int i = 0; i < NUM_PRODUCERS; ++i) {
        if (fork() == 0) {
            producer(i + 1);
            exit(0);
        }
    }

    // Fork consumer
    if (fork() == 0) {
        consumer();
        exit(0);
    }

    // Wait for all child processes to finish
    for (int i = 0; i < NUM_PRODUCERS + 1; ++i) {
        wait(NULL);
    }

    return 0;
}