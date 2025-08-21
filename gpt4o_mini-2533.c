//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <errno.h>

#define MSG_BUFFER_SIZE 100
#define MAX_CLIENTS 5

// Define message structure
struct msg_buffer {
    long msg_type;
    char msg_text[MSG_BUFFER_SIZE];
};

// Function to create a message queue
int create_msg_queue() {
    key_t key = ftok("msg_queue", 65);
    if (key == -1) {
        perror("ftok failed");
        exit(1);
    }

    int msg_id = msgget(key, 0666 | IPC_CREAT);
    if (msg_id == -1) {
        perror("msgget failed");
        exit(1);
    }

    return msg_id;
}

// Function to send a message
void send_message(int msg_id, long type, const char *message) {
    struct msg_buffer message_structure;
    message_structure.msg_type = type;
    strncpy(message_structure.msg_text, message, MSG_BUFFER_SIZE);

    if (msgsnd(msg_id, &message_structure, sizeof(message_structure.msg_text), 0) == -1) {
        perror("msgsnd failed");
        exit(1);
    }
}

// Function to receive a message
void receive_message(int msg_id, long type) {
    struct msg_buffer message_structure;

    if (msgrcv(msg_id, &message_structure, sizeof(message_structure.msg_text), type, 0) == -1) {
        perror("msgrcv failed");
        exit(1);
    }
    
    printf("Received from client %ld: %s\n", message_structure.msg_type, message_structure.msg_text);
}

// Function to configure the message communication style
void client_communication(int client_id, int msg_id) {
    char buffer[MSG_BUFFER_SIZE];
    while (1) {
        printf("Client %d, type your message: ", client_id);
        fgets(buffer, MSG_BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        
        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        send_message(msg_id, client_id, buffer); // Send a message
    }
}

int main() {
    int msg_id = create_msg_queue(); // Create message queue

    pid_t pid;
    for (int i = 1; i <= MAX_CLIENTS; i++) {
        pid = fork(); // Create a new process
        if (pid == 0) {
            client_communication(i, msg_id); // Client communication
            exit(0); // End child process after completion
        } else if (pid < 0) {
            perror("Fork failed");
            exit(1);
        }
    }

    // Server part
    sleep(1); // Ensure clients are ready
    while (1) {
        for (int j = 1; j <= MAX_CLIENTS; j++) {
            receive_message(msg_id, j); // Receive messages from clients
        }
    }

    // Cleanup (not reachable in this example, but good for completeness)
    msgctl(msg_id, IPC_RMID, NULL);
    return 0;
}