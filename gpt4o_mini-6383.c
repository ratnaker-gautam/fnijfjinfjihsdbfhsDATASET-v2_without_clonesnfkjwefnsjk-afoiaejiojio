//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_TEXT 512

// Message structure for IPC
struct msg_buffer {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to handle the messages
void process_message(int msgid) {
    struct msg_buffer message;
    while (1) {
        // Receive messages
        if (msgrcv(msgid, &message, sizeof(message.text), 0, 0) == -1) {
            perror("msgrcv failed");
            exit(EXIT_FAILURE);
        }

        // Break the loop if it's the exit signal
        if (strcmp(message.text, "exit") == 0) {
            printf("Received exit command. Terminating the process.\n");
            break;
        }

        // Print the received message
        printf("Received: %s\n", message.text);
    }
}

void signal_handler(int sig) {
    // In case of interruption, cleanup resources
    printf("Caught signal %d, cleaning up and exiting...\n", sig);
    exit(0);
}

int main() {
    // Message Queue setup
    key_t key;
    int msgid;

    // Generate unique key for the message queue
    if ((key = ftok("progfile", 65)) == -1) {
        perror("ftok failed");
        exit(EXIT_FAILURE);
    }

    // Create message queue and handle failure
    if ((msgid = msgget(key, 0666 | IPC_CREAT)) == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Register signal handlers
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    // Forking a new process
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    // Child Process: Sender
    if (pid == 0) {
        struct msg_buffer message;
        message.msg_type = 1;

        for (int i = 0; i < 5; i++) {
            sprintf(message.text, "Hello from child! Iteration %d", i + 1);
            // Send message to the queue
            if (msgsnd(msgid, &message, sizeof(message.text), 0) == -1) {
                perror("msgsnd failed");
                exit(EXIT_FAILURE);
            }
            sleep(1);
        }

        // Send exit signal
        strcpy(message.text, "exit");
        if (msgsnd(msgid, &message, sizeof(message.text), 0) == -1) {
            perror("msgsnd failed");
            exit(EXIT_FAILURE);
        }
        exit(0);
    } 
    // Parent Process: Receiver
    else {
        printf("Parent Process: Starting to listen for messages...\n");
        process_message(msgid);

        // Wait for child to finish
        wait(NULL);

        // Cleanup message queue
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl failed");
            exit(EXIT_FAILURE);
        }

        printf("Message queue cleaned up. Parent process exiting.\n");
    }

    return 0;
}