//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// Function to send message to another process
void send_message(int sockfd, const char *message) {
    int n = write(sockfd, message, strlen(message));
    if (n < 0) {
        perror("Error sending message");
        exit(1);
    }
}

// Function to receive message from another process
void receive_message(int sockfd, char *message, int max_length) {
    int n = read(sockfd, message, max_length);
    if (n < 0) {
        perror("Error receiving message");
        exit(1);
    }
}

// Function to create a socket and bind it to a port
int create_socket(int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Create an INADDR_ANY address to allow connections from any IP address
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error binding to port");
        exit(1);
    }

    return sockfd;
}

// Function to accept a connection from another process
int accept_connection(int sockfd) {
    int client_sockfd = accept(sockfd, NULL, NULL);
    if (client_sockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    return client_sockfd;
}

// Main function
int main(int argc, char *argv[]) {
    int sockfd = create_socket(12345);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Accept a connection from another process
    int client_sockfd = accept_connection(sockfd);
    if (client_sockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive a message from the other process
    char message[256];
    receive_message(client_sockfd, message, sizeof(message));
    printf("Received message: %s\n", message);

    // Send a message to the other process
    send_message(client_sockfd, "Hello, world!");

    // Close the socket
    close(client_sockfd);

    return 0;
}