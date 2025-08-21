//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <netdb.h>

// Function to create a TCP socket
int create_socket(int port) {
    int sockfd;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to receive data from the socket
int receive_data(int sockfd, char *buffer, int size) {
    int bytes_read = recv(sockfd, buffer, size, 0);
    if (bytes_read == -1) {
        perror("Error receiving data");
        exit(EXIT_FAILURE);
    }
    return bytes_read;
}

// Function to send data to the socket
int send_data(int sockfd, char *buffer, int size) {
    int bytes_sent = send(sockfd, buffer, size, 0);
    if (bytes_sent == -1) {
        perror("Error sending data");
        exit(EXIT_FAILURE);
    }
    return bytes_sent;
}

int main() {
    int sockfd;
    int port = 8080;
    sockfd = create_socket(port);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    char buffer[1024];
    printf("Socket created\n");

    // Accept incoming connection
    int client_sockfd = accept(sockfd, NULL, NULL);
    if (client_sockfd == -1) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }
    printf("Accepted connection from client\n");

    // Receive data from client
    int bytes_read = receive_data(client_sockfd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        perror("Error receiving data");
        exit(EXIT_FAILURE);
    }
    printf("Received data from client: %s\n", buffer);

    // Send response back to client
    strcpy(buffer, "Hello, client!");
    int bytes_sent = send_data(client_sockfd, buffer, strlen(buffer));
    if (bytes_sent == -1) {
        perror("Error sending data");
        exit(EXIT_FAILURE);
    }
    printf("Sent response back to client: %s\n", buffer);

    // Clean up
    close(client_sockfd);
    close(sockfd);

    return 0;
}