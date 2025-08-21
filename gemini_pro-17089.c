//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

#define MSG_SIZE 1024

typedef struct msg_struct {
    long msg_type;
    char msg_text[MSG_SIZE];
} msg_struct;

int main() {
    key_t msg_key;
    int msg_id;
    msg_struct msg;

    // Create a unique key for the message queue.
    msg_key = ftok(".", 'a');

    // Create the message queue.
    msg_id = msgget(msg_key, IPC_CREAT | IPC_EXCL | 0666);

    // Check if the message queue was created successfully.
    if (msg_id == -1) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Read messages from the message queue.
    while (1) {
        // Receive a message from the message queue.
        if (msgrcv(msg_id, &msg, MSG_SIZE, 0, 0) == -1) {
            perror("msgrcv");
            return EXIT_FAILURE;
        }

        // Print the message.
        printf("Received message: %s\n", msg.msg_text);

        // Check if the message is a termination message.
        if (strcmp(msg.msg_text, "exit") == 0) {
            break;
        }
    }

    // Destroy the message queue.
    if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}