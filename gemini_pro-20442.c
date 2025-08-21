//GEMINI-pro DATASET v1.0 Category: Networking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Define the port number for the server
#define PORT 8080

// A simple function to send data to the server
int send_data(int sockfd, char *data, int data_len) {
    // Send the data to the server
    int sent_bytes = send(sockfd, data, data_len, 0);

    // Check if the data was sent successfully
    if (sent_bytes < 0) {
        perror("Error sending data to server");
        return -1;
    }

    return sent_bytes;
}

// A simple function to receive data from the server
int receive_data(int sockfd, char *buffer, int buffer_len) {
    // Receive data from the server
    int received_bytes = recv(sockfd, buffer, buffer_len, 0);

    // Check if the data was received successfully
    if (received_bytes < 0) {
        perror("Error receiving data from server");
        return -1;
    }

    return received_bytes;
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was created successfully
    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    int connect_status = connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr));

    // Check if the connection was successful
    if (connect_status < 0) {
        perror("Error connecting to server");
        return -1;
    }

    // Send a message to the server
    char *message = "Hello from client!";
    int sent_bytes = send_data(sockfd, message, strlen(message));

    // Check if the message was sent successfully
    if (sent_bytes < 0) {
        return -1;
    }

    // Receive a message from the server
    char buffer[1024];
    int received_bytes = receive_data(sockfd, buffer, sizeof(buffer));

    // Check if the message was received successfully
    if (received_bytes < 0) {
        return -1;
    }

    // Print the message from the server
    printf("Received message from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}