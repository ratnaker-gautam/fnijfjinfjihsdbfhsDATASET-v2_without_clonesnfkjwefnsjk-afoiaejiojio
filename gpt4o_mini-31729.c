//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MAX_TEXT 100
#define MESSAGE_TYPE 1

typedef struct message {
    long msg_type;
    char msg_text[MAX_TEXT];
} message_t;

// Function to send a message
void send_message(int msgid, const char *text) {
    message_t msg;
    msg.msg_type = MESSAGE_TYPE;
    strncpy(msg.msg_text, text, MAX_TEXT);

    if (msgsnd(msgid, (void *)&msg, sizeof(msg.msg_text), 0) == -1) {
        perror("msgsnd failed");
        exit(EXIT_FAILURE);
    }
}

// Function to receive a message
void receive_message(int msgid) {
    message_t msg;

    if (msgrcv(msgid, (void *)&msg, sizeof(msg.msg_text), MESSAGE_TYPE, 0) == -1) {
        perror("msgrcv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", msg.msg_text);
}

int main() {
    // Create a unique key for the message queue
    key_t key = ftok("msgqueue_file", 'B');
    if (key == -1) {
        perror("ftok failed");
        exit(EXIT_FAILURE);
    }

    // Create a message queue
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    if (fork() == 0) {
        // Child Process (Sender)
        for (int i = 0; i < 5; i++) {
            char text[MAX_TEXT];
            snprintf(text, sizeof(text), "Message %d from Sender", i + 1);
            send_message(msgid, text);
            printf("Sending: %s\n", text);
            sleep(1); // Wait before sending next message
        }
        exit(EXIT_SUCCESS);
    } else {
        // Parent Process (Receiver)
        for (int i = 0; i < 5; i++) {
            receive_message(msgid);
        }

        // Clean up the message queue
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl failed");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}