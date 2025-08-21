//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEXT 100
#define MSG_KEY 12345

typedef struct msg_buffer {
    long msg_type;
    char msg_text[MAX_TEXT];
} message_buf;

void produce_message(int msgid) {
    message_buf message;
    time_t t;

    // Seed random number generator for message content
    srand((unsigned) time(&t));

    for (int i = 0; i < 5; i++) {
        message.msg_type = 1;  // Message type
        snprintf(message.msg_text, MAX_TEXT, "Message number %d: %d", i + 1, rand() % 100);
        
        // Send the message
        if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd failed");
            exit(EXIT_FAILURE);
        }
        printf("Producer sent: %s\n", message.msg_text);
        sleep(1);  // sleep for a while before sending next message
    }
}

void consume_message(int msgid) {
    message_buf message;

    for (int i = 0; i < 5; i++) {
        // Receive the message
        if (msgrcv(msgid, &message, sizeof(message.msg_text), 1, 0) == -1) {
            perror("msgrcv failed");
            exit(EXIT_FAILURE);
        }
        printf("Consumer received: %s\n", message.msg_text);
    }
}

int main() {
    int msgid;

    // Create the message queue
    if ((msgid = msgget(MSG_KEY, 0666 | IPC_CREAT)) == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    if (fork() == 0) {
        // Child process: Producer
        produce_message(msgid);
        exit(EXIT_SUCCESS);
    } else {
        // Parent process: Consumer
        consume_message(msgid);
        
        // Cleanup message queue after use
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl failed");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}