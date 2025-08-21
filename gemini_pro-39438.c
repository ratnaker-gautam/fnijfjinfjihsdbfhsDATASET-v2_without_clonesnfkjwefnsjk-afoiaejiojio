//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Message queue structure
struct msg_buffer {
    long msg_type;
    char msg_text[100];
};

// Function to create a message queue
int create_message_queue() {
    // Get the key for the message queue
    key_t key = ftok(".", 'a');

    // Create the message queue
    int msg_id = msgget(key, IPC_CREAT | 0666);

    // Check if the message queue was created successfully
    if (msg_id < 0) {
        perror("Error creating message queue");
        exit(EXIT_FAILURE);
    }

    // Return the message queue ID
    return msg_id;
}

// Function to send a message to a message queue
void send_message(int msg_id, long msg_type, char *msg_text) {
    // Create a message buffer
    struct msg_buffer msg;

    // Set the message type
    msg.msg_type = msg_type;

    // Copy the message text into the message buffer
    strcpy(msg.msg_text, msg_text);

    // Send the message
    int ret = msgsnd(msg_id, &msg, sizeof(msg.msg_text), 0);

    // Check if the message was sent successfully
    if (ret < 0) {
        perror("Error sending message");
        exit(EXIT_FAILURE);
    }
}

// Function to receive a message from a message queue
void receive_message(int msg_id, long msg_type) {
    // Create a message buffer
    struct msg_buffer msg;

    // Receive the message
    int ret = msgrcv(msg_id, &msg, sizeof(msg.msg_text), msg_type, 0);

    // Check if the message was received successfully
    if (ret < 0) {
        perror("Error receiving message");
        exit(EXIT_FAILURE);
    }

    // Print the message
    printf("Message received: %s\n", msg.msg_text);
}

// Main function
int main() {
    // Create the message queue
    int msg_id = create_message_queue();

    // Send a message to the message queue
    send_message(msg_id, 1, "Hello from process 1");

    // Receive a message from the message queue
    receive_message(msg_id, 1);

    // Send a message to the message queue
    send_message(msg_id, 2, "Hello from process 2");

    // Receive a message from the message queue
    receive_message(msg_id, 2);

    // Remove the message queue
    msgctl(msg_id, IPC_RMID, NULL);

    return 0;
}