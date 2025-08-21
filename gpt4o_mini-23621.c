//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_TEXT 512

// Define the message structure
struct message {
    long msg_type;
    char text[MAX_TEXT];
};

// Function to print messages that we send and receive
void print_message(const char *action, const char *msg) {
    printf("%s: %s\n", action, msg);
}

int main() {
    // Create a message queue
    key_t key = ftok("msgqueuefile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);
    
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }

    // Forking the process
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        // Parent process - sender
        struct message msg;
        msg.msg_type = 1;
        
        // Sending messages to the child process
        for (int i = 0; i < 5; i++) {
            snprintf(msg.text, sizeof(msg.text), "Hello Child! This is message number %d.", i + 1);
            print_message("Parent Sending", msg.text);
            
            // Send message to the queue
            if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
                perror("msgsnd failed");
                exit(EXIT_FAILURE);
            }
            sleep(1); // Wait for a second before the next message
        }

        // Send exit message
        msg.msg_type = 1; // Resetting message type for exit signal
        snprintf(msg.text, sizeof(msg.text), "exit");
        print_message("Parent Sending", msg.text);
        msgsnd(msgid, &msg, sizeof(msg.text), 0);
        
        // Wait for child to finish
        wait(NULL);
        
        // Clean up message queue
        msgctl(msgid, IPC_RMID, NULL);
    } else {
        // Child process - receiver
        struct message msg;
        
        // Listening for messages
        while (1) {
            // Receive message from the queue
            if (msgrcv(msgid, &msg, sizeof(msg.text), 1, 0) == -1) {
                perror("msgrcv failed");
                exit(EXIT_FAILURE);
            }
            
            if (strcmp(msg.text, "exit") == 0) {
                print_message("Child Received", "Exit signal received. Terminating...");
                break; // Break the loop on receiving exit message
            }
            
            print_message("Child Received", msg.text);
        }
    }

    return 0;
}