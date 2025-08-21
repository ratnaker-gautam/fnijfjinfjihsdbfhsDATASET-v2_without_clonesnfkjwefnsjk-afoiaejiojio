//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Ken Thompson
#include <stdio.h> 
#include <stdlib.h> 
#include <unistd.h> 
#include <sys/types.h> 
#include <sys/ipc.h> 
#include <sys/msg.h> 

#define MSG_SIZE 100 

// Message structure for IPC
struct msg_buffer {
    long msg_type;
    char msg_text[MSG_SIZE];
};

// Function to create a message queue
int create_msg_queue() {
    key_t key = ftok("msgqueue", 65); // Create a unique key
    int msg_id = msgget(key, 0666 | IPC_CREAT); // Create message queue
    if (msg_id == -1) {
        perror("msgget failed");
        exit(1);
    }
    return msg_id;
}

// Function to send message
void send_message(int msg_id) {
    struct msg_buffer message;
    message.msg_type = 1; // Set message type

    while (1) {
        printf("Enter message: ");
        fgets(message.msg_text, MSG_SIZE, stdin);

        // Send message
        if (msgsnd(msg_id, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd failed");
            exit(1);
        }

        // For demonstration, we'll break when the user types 'exit'
        if (strncmp(message.msg_text, "exit", 4) == 0) {
            break;
        }
    }
}

// Function to receive messages
void receive_message(int msg_id) {
    struct msg_buffer message;

    while (1) {
        // Receive message
        if (msgrcv(msg_id, &message, sizeof(message.msg_text), 1, 0) == -1) {
            perror("msgrcv failed");
            exit(1);
        }

        // Print the received message
        printf("Received: %s", message.msg_text);

        // For demonstration, we'll break when the user types "exit"
        if (strncmp(message.msg_text, "exit", 4) == 0) {
            break;
        }
    }
}

// Main function to demonstrate IPC
int main() {
    int msg_id = create_msg_queue(); // Create the message queue

    pid_t pid = fork(); // Create a child process

    if (pid == -1) {
        perror("Fork failed");
        exit(1);
    }

    if (pid > 0) {
        // Parent process sends messages
        send_message(msg_id);
        // Wait for child to finish
        wait(NULL);
    } else {
        // Child process receives messages
        receive_message(msg_id);
    }

    // Clean up
    msgctl(msg_id, IPC_RMID, NULL); // Destroy message queue
    return 0;
}