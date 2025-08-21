//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_TEXT 1024

struct message {
    long msg_type;
    char text[MAX_TEXT];
};

int main() {
    key_t key;
    int msg_id;
    struct message msg;

    // Generating a unique key
    key = ftok("message_queue.c", 65);
    if (key == -1) {
        perror("Failed to generate key");
        return EXIT_FAILURE;
    }

    // Creating a message queue
    msg_id = msgget(key, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        perror("Failed to create message queue");
        return EXIT_FAILURE;
    }

    // Forking to create a child process
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        return EXIT_FAILURE;
    }

    // Child process
    if (pid == 0) {
        // Sending messages
        msg.msg_type = 1;  // Message type
        for (int i = 0; i < 5; i++) {
            snprintf(msg.text, sizeof(msg.text), "Message %d from child!", i + 1);
            if (msgsnd(msg_id, &msg, sizeof(msg.text), 0) < 0) {
                perror("Failed to send message");
                exit(EXIT_FAILURE);
            }
            printf("Child sent: %s\n", msg.text);
            sleep(1);  // Sleep for a moment to simulate work
        }
        return EXIT_SUCCESS;
    }

    // Parent process
    else {
        // Receiving messages
        sleep(2);  // Give some time for child to send messages
        
        for (int i = 0; i < 5; i++) {
            if (msgrcv(msg_id, &msg, sizeof(msg.text), 0, 0) < 0) {
                perror("Failed to receive message");
                exit(EXIT_FAILURE);
            }
            printf("Parent received: %s\n", msg.text);
        }

        // Cleanup: Remove the message queue
        if (msgctl(msg_id, IPC_RMID, NULL) == -1) {
            perror("Failed to delete message queue");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}