//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MSG_SIZE 100   // Message size
#define PROJECT_ID 'A' // Project identifier for IPC key
#define SERVER_MSG_TYPE 1 // Server message type
#define CLIENT_MSG_TYPE 2 // Client message type

// Message structure for communication
struct msg_buffer {
    long msg_type;         // Message type
    char msg_text[MSG_SIZE];  // Message text
};

// Function to create a message queue
int create_message_queue() {
    key_t key = ftok("msg_queue", PROJECT_ID);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }
    
    int msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }
    return msgid;
}

// Server process
void server_process(int msgid) {
    struct msg_buffer message;
    
    while (1) {
        // Receive message from client
        if (msgrcv(msgid, &message, sizeof(message.msg_text), CLIENT_MSG_TYPE, 0) == -1) {
            perror("msgrcv");
            exit(1);
        }
        
        printf("Server received: %s\n", message.msg_text);

        // Process the message (simple upper-case conversion)
        for (int i = 0; message.msg_text[i] != '\0'; i++) {
            message.msg_text[i] = toupper(message.msg_text[i]);
        }

        // Prepare the response
        message.msg_type = SERVER_MSG_TYPE;
        if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
        printf("Server sent: %s\n", message.msg_text);
    }
}

// Client process
void client_process(int msgid) {
    struct msg_buffer message;
    
    // Send message to server
    snprintf(message.msg_text, MSG_SIZE, "Hello Server!");
    message.msg_type = CLIENT_MSG_TYPE;

    if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
        perror("msgsnd");
        exit(1);
    }
    printf("Client sent: %s\n", message.msg_text);

    // Receive response from server
    if (msgrcv(msgid, &message, sizeof(message.msg_text), SERVER_MSG_TYPE, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }

    printf("Client received: %s\n", message.msg_text);
}

int main() {
    int msgid = create_message_queue();

    // Fork to create a server and client process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        // This block executes in the client process
        client_process(msgid);
    } else {
        // This block executes in the server process
        server_process(msgid);
        // Wait for child process to prevent zombie process
        wait(NULL);
        // Clean up message queue
        msgctl(msgid, IPC_RMID, NULL);
    }

    return 0;
}