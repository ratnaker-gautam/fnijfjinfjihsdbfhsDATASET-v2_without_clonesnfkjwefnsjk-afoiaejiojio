//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <sys/types.h>

// Define message structure
#define MAX_TEXT 512

struct message {
    long msg_type;
    char text[MAX_TEXT];
};

int main() {
    key_t key;
    int msgid;
    struct message msg;

    // Generate a unique key
    key = ftok("progfile", 65);
    
    // Create a message queue and check for errors
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }
    
    // Fork a process for the server
    pid_t pid = fork();
    
    if (pid == 0) { // Child process (Server)
        while (1) {
            // Receive message from the client
            if (msgrcv(msgid, &msg, sizeof(msg.text), 1, 0) == -1) {
                perror("msgrcv failed");
                exit(EXIT_FAILURE);
            }
            printf("Server received: %s\n", msg.text);
            
            // Check for termination command
            if (strcmp(msg.text, "exit") == 0) {
                break;
            }

            // Prepare reply message
            sprintf(msg.text, "Ack: %s", msg.text);
            msg.msg_type = 2;

            // Send reply back to the client
            if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
                perror("msgsnd failed");
                exit(EXIT_FAILURE);
            }
        }
        exit(EXIT_SUCCESS);
    } else if (pid > 0) { // Parent process (Client)
        while (1) {
            // Get user input
            printf("Client: ");
            fgets(msg.text, MAX_TEXT, stdin);
            msg.text[strcspn(msg.text, "\n")] = 0; // Remove newline character
            
            // Prepare message to send
            msg.msg_type = 1;

            // Send message to the server
            if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {
                perror("msgsnd failed");
                exit(EXIT_FAILURE);
            }

            // Exit condition
            if (strcmp(msg.text, "exit") == 0) {
                break;
            }

            // Receive reply from the server
            if (msgrcv(msgid, &msg, sizeof(msg.text), 2, 0) == -1) {
                perror("msgrcv failed");
                exit(EXIT_FAILURE);
            }
            // Display the server's response
            printf("Server replied: %s\n", msg.text);
        }
        
        // Cleanup
        msgctl(msgid, IPC_RMID, NULL);
        wait(NULL); // Wait for child process to finish
        exit(EXIT_SUCCESS);
    } else { // Fork failed
        perror("fork failed");
        exit(EXIT_FAILURE);
    }
}