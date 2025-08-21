//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

// Function to send a message to a specified IP address and port
void sendMessage(char* ipAddress, int port, char* message) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    struct sockaddr_in serverAddr;
    bzero((char*)&serverAddr, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    if (inet_pton(AF_INET, ipAddress, &serverAddr.sin_addr) <= 0) {
        perror("ERROR converting IP address");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("ERROR connecting to server");
        exit(1);
    }

    char buffer[1024];
    strcpy(buffer, message);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("ERROR sending message");
        exit(1);
    }

    close(sockfd);
}

// Function to receive a message from a specified IP address and port
char* receiveMessage(char* ipAddress, int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    struct sockaddr_in serverAddr;
    bzero((char*)&serverAddr, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    if (inet_pton(AF_INET, ipAddress, &serverAddr.sin_addr) <= 0) {
        perror("ERROR converting IP address");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("ERROR connecting to server");
        exit(1);
    }

    char buffer[1024];
    int bytesRead = read(sockfd, buffer, 1024);
    if (bytesRead <= 0) {
        perror("ERROR receiving message");
        exit(1);
    }

    close(sockfd);

    return buffer;
}

int main() {
    char ipAddress[] = "127.0.0.1";
    int port = 8080;
    char message[] = "Hello, TCP/IP!";

    sendMessage(ipAddress, port, message);

    char* receivedMessage = receiveMessage(ipAddress, port);
    printf("Received Message: %s\n", receivedMessage);

    return 0;
}