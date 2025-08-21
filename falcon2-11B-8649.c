//Falcon2-11B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

void send_message(int sockfd, char* message) {
    int bytes_sent = send(sockfd, message, strlen(message), 0);
    if (bytes_sent == -1) {
        printf("Error sending message\n");
    }
    printf("Sent: %s\n", message);
}

void receive_message(int sockfd, char* buffer, int buffer_size) {
    int bytes_received = recv(sockfd, buffer, buffer_size, 0);
    if (bytes_received == -1) {
        printf("Error receiving message\n");
    }
    printf("Received: %s\n", buffer);
}

int main() {
    int sockfd, new_socket, bytes_recv;
    struct sockaddr_in server_address;
    char buffer[1024];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(sockfd, (struct sockaddr*)NULL, NULL)) < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // Send a welcome message
        printf("Connected to: ");
        receive_message(new_socket, buffer, sizeof(buffer));
        printf("%s\n", buffer);

        // Receive and display a message from the client
        send_message(new_socket, "Welcome to the chat server!\n");
        receive_message(new_socket, buffer, sizeof(buffer));
        printf("Client: %s\n", buffer);

        // Close the connection
        close(new_socket);
    }

    return 0;
}