//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define MAX 100

// Function to print the error message
void error(char *message) {
    perror(message);
    exit(1);
}

// Function to create a socket
int create_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error("socket failed");
    }
    return sockfd;
}

// Function to connect to the server
int connect_to_server(int sockfd, struct sockaddr_in serv_addr) {
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        error("Connect failed");
    }
    return sockfd;
}

// Function to send data to the server
int send_data(int sockfd, char *data) {
    if (send(sockfd, data, strlen(data), 0) == -1) {
        error("Send failed");
    }
    return sockfd;
}

// Function to receive data from the server
int receive_data(int sockfd, char *buffer, int buffer_size) {
    int bytes_received;
    if ((bytes_received = recv(sockfd, buffer, buffer_size, 0)) == -1) {
        error("Receive failed");
    }
    return bytes_received;
}

// Function to close the socket
void close_socket(int sockfd) {
    if (close(sockfd) == -1) {
        error("Close failed");
    }
}

int main() {
    int sockfd, newsockfd, portno, clilen, bytes_received;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;

    // Create socket
    sockfd = create_socket();

    // Set the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8080);

    // Connect to the server
    connect_to_server(sockfd, serv_addr);

    // Send data to the server
    send_data(sockfd, "Hello, World!");

    // Receive data from the server
    bytes_received = receive_data(sockfd, buffer, MAX);
    printf("Received data: %s\n", buffer);

    // Close the socket
    close_socket(sockfd);

    return 0;
}