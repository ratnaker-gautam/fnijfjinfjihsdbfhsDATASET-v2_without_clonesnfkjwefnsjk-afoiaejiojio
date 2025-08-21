//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>
#include <string.h>

#define MAX_MESSAGE_SIZE 100
#define TRUE 1
#define FALSE 0
#define QUEUE_KEY 1234

// Define message structure
typedef struct {
    long mtype;
    char mtext[MAX_MESSAGE_SIZE];
} message_t;

// Function to print current date and time
void print_timestamp() {
    time_t now = time(NULL);
    char *timestamp = ctime(&now);
    printf("%s", timestamp);
}

// Function to send message to queue
void send_message(int queue_id, char *message) {
    message_t msg;
    strcpy(msg.mtext, message);
    msg.mtype = 1;
    if (msgsnd(queue_id, &msg, strlen(msg.mtext), 0) == -1) {
        printf("Error sending message!\n");
        exit(1);
    }
}

// Function to receive message from queue
void receive_message(int queue_id, message_t *msg_buffer) {
    int msg_size = sizeof(message_t);
    if (msgrcv(queue_id, msg_buffer, msg_size, 1, 0) == -1) {
        printf("Error receiving message!\n");
        exit(1);
    }
    printf("Received message: %s\n", msg_buffer->mtext);
}

// Main function
int main() {
    int queue_id;
    message_t msg_buffer;

    // Create message queue
    if (msgget(QUEUE_KEY, 0666 | IPC_CREAT) == -1) {
        printf("Error creating message queue!\n");
        exit(1);
    }
    print_timestamp();
    printf("Message queue created with ID: %d\n", msgget(QUEUE_KEY, 0));

    // Send initial message
    send_message(msgget(QUEUE_KEY, 0), "Hello, World!");
    print_timestamp();

    // Receive initial message
    receive_message(msgget(QUEUE_KEY, 0), &msg_buffer);
    print_timestamp();

    // Destroy message queue
    if (msgctl(msgget(QUEUE_KEY, 0), IPC_RMID, NULL) == -1) {
        printf("Error destroying message queue!\n");
        exit(1);
    }
    print_timestamp();

    return 0;
}