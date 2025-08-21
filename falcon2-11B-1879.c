//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

// Function to receive data from client
int receiveData(int sockfd, char *buffer, int size) {
    int bytes_recv;

    bytes_recv = recv(sockfd, buffer, size, 0);
    if (bytes_recv < 0) {
        perror("recv");
        return -1;
    }

    return bytes_recv;
}

// Function to send data to client
int sendData(int sockfd, char *buffer, int size) {
    int bytes_sent;

    bytes_sent = send(sockfd, buffer, size, 0);
    if (bytes_sent < 0) {
        perror("send");
        return -1;
    }

    return bytes_sent;
}

// Main function
int main(int argc, char *argv[]) {
    int sockfd; // Socket descriptor
    struct sockaddr_in server_addr; // Server address

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Initialize the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return -1;
    }

    // Receive data from client
    char buffer[100];
    int size = receiveData(sockfd, buffer, sizeof(buffer));

    // Send response to client
    sendData(sockfd, "Received your message.", size);

    return 0;
}