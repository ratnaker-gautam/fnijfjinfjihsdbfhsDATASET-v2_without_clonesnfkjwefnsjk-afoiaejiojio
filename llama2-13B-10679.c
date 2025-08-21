//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_NAME_LEN 256
#define MAX_MESSAGE_LEN 512

// Structure to hold the message and the name of the person who sent it
typedef struct {
    char name[MAX_NAME_LEN];
    char message[MAX_MESSAGE_LEN];
} message_t;

// Function to handle incoming messages
void handle_message(int sock, message_t *message) {
    // Print the name and message of the sender
    printf("Received message from %s:\n%s\n", message->name, message->message);

    // Print a cheerful response
    printf("Hello there, %s! That's a great message you sent. Keep 'em coming! :D\n", message->name);

    // Send a cheerful response back to the sender
    send(sock, "Hello there, %s! That's a great message you sent. Keep 'em coming! :D\n", message->name, strlen("Hello there, %s! That's a great message you sent. Keep 'em coming! :D\n"));
}

// Function to listen for incoming messages
void listen_for_messages() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    printf("Listening for incoming messages...\n");

    while (1) {
        message_t message;
        socklen_t client_len = sizeof(message);
        int client_sock = accept(sock, (struct sockaddr *)&message.name, &client_len);
        if (client_sock < 0) {
            perror("Error accepting incoming connection");
            exit(1);
        }

        read(client_sock, &message, client_len);
        handle_message(client_sock, &message);
        close(client_sock);
    }
}

int main() {
    listen_for_messages();
    return 0;
}