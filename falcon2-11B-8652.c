//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the constants
#define PORT 12345

// Function to create a socket
int create_socket() {
    int sockfd;
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Create a server socket address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the address structure
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind() error");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen() error");
        exit(1);
    }

    return sockfd;
}

// Function to accept a connection
int accept_connection(int sockfd) {
    int client_socket;

    // Accept the connection
    client_socket = accept(sockfd, NULL, NULL);

    // Check if the connection is successful
    if (client_socket < 0) {
        perror("accept() error");
        exit(1);
    }

    return client_socket;
}

// Function to send a message to the client
int send_message(int sockfd, const char* message) {
    int bytes_sent;

    // Send the message
    bytes_sent = send(sockfd, message, strlen(message), 0);

    // Check if the message was sent successfully
    if (bytes_sent < 0) {
        perror("send() error");
        exit(1);
    }

    return bytes_sent;
}

// Function to receive a message from the client
int receive_message(int sockfd, char* message, int max_length) {
    int bytes_received;

    // Receive the message
    bytes_received = recv(sockfd, message, max_length, 0);

    // Check if the message was received successfully
    if (bytes_received < 0) {
        perror("recv() error");
        exit(1);
    }

    return bytes_received;
}

// Function to close the socket
void close_socket(int sockfd) {
    close(sockfd);
}

int main() {
    // Create a socket
    int sockfd = create_socket();

    // Accept the connection
    int client_socket = accept_connection(sockfd);

    // Receive the message
    char message[1024];
    int bytes_received = receive_message(client_socket, message, sizeof(message));

    // Print the received message
    printf("Received message: %s\n", message);

    // Send a response to the client
    send_message(client_socket, "Hello from the server!");

    // Close the socket
    close_socket(client_socket);

    return 0;
}