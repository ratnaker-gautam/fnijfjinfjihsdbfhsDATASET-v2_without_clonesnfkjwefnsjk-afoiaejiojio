//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <time.h>

#define MAX_TEXT 512
#define MESSAGE_QUEUE_KEY 12345

// Structure to hold the message
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to create the message queue
int create_message_queue() {
    int msg_id = msgget(MESSAGE_QUEUE_KEY, IPC_CREAT | 0666);
    if (msg_id == -1) {
        perror("The ancient wizards could not create the message queue!");
        exit(EXIT_FAILURE);
    }
    return msg_id;
}

// The herald process to send messages
void herald(int msg_id) {
    struct message msg;
    msg.msg_type = 1;

    for (int i = 1; i <= 5; i++) {
        sprintf(msg.text, "Hear Ye! Hear Ye! Message number %d from the Herald!", i);
        if (msgsnd(msg_id, &msg, sizeof(msg.text), 0) == -1) {
            perror("The messenger failed to send a message!");
            exit(EXIT_FAILURE);
        }
        printf("%s\n", msg.text);
        sleep(1); // Wait a moment before announcing the next message
    }
}

// The knight process to receive messages
void knight(int msg_id) {
    struct message msg;

    for (int i = 1; i <= 5; i++) {
        if (msgrcv(msg_id, &msg, sizeof(msg.text), 0, 0) == -1) {
            perror("The noble knight could not retrieve the message!");
            exit(EXIT_FAILURE);
        }
        printf("The knight received: %s\n", msg.text);
        sleep(2); // Delay to ponder upon the message
    }
}

// The main function enacts the performance
int main() {
    // Create message queue
    int msg_id = create_message_queue();

    // Fork the process to create Herald and Knight
    pid_t pid = fork();

    if (pid < 0) {
        perror("The fates have conspired against us; fork failed!");
        exit(EXIT_FAILURE);
    } 
    else if (pid == 0) {
        // In the realm of the Herald
        herald(msg_id);
    } 
    else {
        // In the realm of the Knight
        knight(msg_id);

        // Await the herald's final horns and clean up
        wait(NULL); // Wait for the herald (child) to finish
        msgctl(msg_id, IPC_RMID, NULL); // Remove the message queue
        printf("The message queue has been purged, and the realm is at peace.\n");
    }
    
    return 0;
}