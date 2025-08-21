//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int sendMessage(int sockfd, char* message, int len) {
    if (send(sockfd, message, len, 0) < 0) {
        perror("send");
        exit(1);
    }
    return 0;
}

int receiveResponse(int sockfd, char* buffer, int maxlen) {
    int n;
    n = recv(sockfd, buffer, maxlen, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }
    return n;
}

int main() {
    int sockfd, n;
    struct sockaddr_in serverAddr;
    char buffer[100];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send a message to the server
    sendMessage(sockfd, "Hello, server!", 14);

    // Receive a response from the server
    int responseLen = receiveResponse(sockfd, buffer, sizeof(buffer));
    printf("Response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}