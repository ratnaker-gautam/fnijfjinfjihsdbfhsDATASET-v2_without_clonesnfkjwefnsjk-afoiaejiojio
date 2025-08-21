//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

// Structure to store client information
struct client {
    int sock;  // Socket for communication
    char name[50]; // Client name
    char message[50]; // Message from client
};

// Function to create a socket
int create_socket(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind a socket
void bind_socket(int sock, struct sockaddr_in serv_addr) {
    memset(&serv_addr, 0, sizeof(struct sockaddr_in));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(struct sockaddr_in)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }
}

// Function to listen for incoming connections
void listen_socket(int sock) {
    listen(sock, 3); // Listen for 3 incoming connections
}

// Function to accept an incoming connection
int accept_connection(int sock) {
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(struct sockaddr_in);
    int new_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);

    if (new_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    return new_sock;
}

// Function to handle client messages
void handle_message(int sock, char *message) {
    // Print the message from the client
    printf("Client says: %s\n", message);

    // Send a response back to the client
    char *response = "Hello, client!";
    send(sock, response, strlen(response), 0);
}

int main(int argc, char *argv[]) {
    // Create a server socket
    int sock = create_socket();

    // Bind the server socket to a specific address and port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);
    bind_socket(sock, serv_addr);

    // Listen for incoming connections
    listen_socket(sock);

    // Accept an incoming connection
    int new_sock = accept_connection(sock);

    // Handle messages from the client
    char message[BUFFER_SIZE];
    while (recv(new_sock, message, BUFFER_SIZE, 0) > 0) {
        handle_message(new_sock, message);
    }

    // Close the socket
    close(new_sock);

    return 0;
}