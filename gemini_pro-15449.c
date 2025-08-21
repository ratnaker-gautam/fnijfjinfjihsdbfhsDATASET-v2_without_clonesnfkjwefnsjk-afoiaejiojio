//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Which queue you're using?
#define QUEUE_KEY 12345

// Messaging formats
#define MSG_TYPE_A 1
#define MSG_TYPE_B 2

// Message structure
typedef struct {
    long mtype;          // Message type
    char mtext[100];      // Message text
} message_t;

// Create a message queue
int create_queue() {
    int queue_id = msgget(QUEUE_KEY, IPC_CREAT | 0666);
    if (queue_id < 0) {
        perror("Error creating message queue");
        exit(EXIT_FAILURE);
    }
    return queue_id;
}

// Send a message to the queue
void send_message(int queue_id, long type, char *text) {
    message_t msg;
    msg.mtype = type;
    strcpy(msg.mtext, text);
    if (msgsnd(queue_id, &msg, sizeof(message_t) - sizeof(long), 0) < 0) {
        perror("Error sending message");
        exit(EXIT_FAILURE);
    }
}

// Receive a message from the queue
void receive_message(int queue_id, long type) {
    message_t msg;
    if (msgrcv(queue_id, &msg, sizeof(message_t) - sizeof(long), type, 0) < 0) {
        perror("Error receiving message");
        exit(EXIT_FAILURE);
    }
    printf("Received message: %s\n", msg.mtext);
}

// Main function
int main() {
    int queue_id = create_queue();

    // Send a message of type A
    send_message(queue_id, MSG_TYPE_A, "Hello from A!");

    // Receive a message of type A
    receive_message(queue_id, MSG_TYPE_A);

    // Send a message of type B
    send_message(queue_id, MSG_TYPE_B, "Hello from B!");

    // Receive a message of type B
    receive_message(queue_id, MSG_TYPE_B);

    return EXIT_SUCCESS;
}