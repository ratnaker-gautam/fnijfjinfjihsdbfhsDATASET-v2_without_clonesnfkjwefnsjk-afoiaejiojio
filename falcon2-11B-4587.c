//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

// Function to create a socket
int createSocket(int domain, int type, int protocol) {
    int sockfd;
    if ((sockfd = socket(domain, type, protocol)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to bind socket to IP and port
void bindSocket(int sockfd, struct sockaddr_in serverAddr) {
    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
}

// Function to accept connection from client
int acceptConnection(int sockfd) {
    struct sockaddr_in clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);
    int clientSocket = accept(sockfd, (struct sockaddr *)&clientAddr, &clientAddrLen);
    if (clientSocket == -1) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    printf("Connection accepted from %s:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));
    return clientSocket;
}

// Function to send message to client
void sendMessage(int sockfd, char* message) {
    if (send(sockfd, message, strlen(message), 0) == -1) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
}

// Function to receive message from client
char* receiveMessage(int sockfd) {
    char buffer[256];
    int bytesReceived = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytesReceived == -1) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
    return buffer;
}

// Function to close socket
void closeSocket(int sockfd) {
    if (close(sockfd) == -1) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main(int argc, char* argv[]) {
    int sockfd, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);

    // Create socket
    sockfd = createSocket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind socket to IP and port
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    bindSocket(sockfd, serverAddr);

    // Accept connection from client
    clientSocket = acceptConnection(sockfd);
    if (clientSocket == -1) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Send message to client
    sendMessage(clientSocket, "Welcome to the server!");

    // Receive message from client
    char* message = receiveMessage(clientSocket);
    printf("Received message: %s\n", message);

    // Close socket
    closeSocket(clientSocket);
    closeSocket(sockfd);

    return 0;
}