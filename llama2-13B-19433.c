//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_LINE 1024

struct mail_message {
    char *from;
    char *to;
    char *subject;
    char *body;
};

int main(void) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_LINE];
    struct mail_message message;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted from client IP address %s and port %d...\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read the client's message
        read(client_sock, buffer, MAX_LINE);
        printf("Received message from client: %s\n", buffer);

        // Parse the message and extract the sender, recipient, and subject
        parse_message(buffer, &message);

        // Send a response back to the client
        send_response(client_sock, message.from, message.to, message.subject, message.body);

        // Close the connection
        close(client_sock);
    }

    return 0;
}

// Parse the message and extract the sender, recipient, and subject
void parse_message(char *message, struct mail_message *message_struct) {
    char *token, *next_token;
    int i = 0;

    // Extract the sender
    token = strtok(message, " ");
    if (token == NULL) {
        printf("No sender provided\n");
        return;
    }
    message_struct->from = token;

    // Extract the recipient
    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("No recipient provided\n");
        return;
    }
    message_struct->to = token;

    // Extract the subject
    token = strtok(NULL, "\n");
    if (token == NULL) {
        printf("No subject provided\n");
        return;
    }
    message_struct->subject = token;

    // Extract the body
    message_struct->body = strtok(NULL, "\n");
}

// Send a response back to the client
void send_response(int sock, char *from, char *to, char *subject, char *body) {
    char response[1024];
    sprintf(response, "From: %s\nTo: %s\nSubject: %s\n\n%s", from, to, subject, body);
    send(sock, response, strlen(response), 0);
}