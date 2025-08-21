//Falcon2-11B DATASET v1.0 Category: Error handling ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <sys/time.h>

// A wrapper function for network sockets
int connectSocket(int sockfd, const struct sockaddr* addr, socklen_t addrlen) {
    if (connect(sockfd, addr, addrlen) < 0) {
        perror("connect");
        return -1;
    }
    return 0;
}

// A wrapper function for sending data over a network socket
int sendMessage(int sockfd, char* message, size_t length) {
    if (send(sockfd, message, length, 0) < 0) {
        perror("send");
        return -1;
    }
    return 0;
}

// A wrapper function for receiving data over a network socket
int receiveMessage(int sockfd, char* buffer, size_t bufferSize) {
    ssize_t bytesRead = recv(sockfd, buffer, bufferSize, 0);
    if (bytesRead < 0) {
        perror("recv");
        return -1;
    }
    return bytesRead;
}

int main() {
    int sockfd = -1;
    int addrLen = sizeof(struct sockaddr_in);
    char buffer[1024];
    struct timeval timeout;

    // Set up the environment
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Connect to the server
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8888);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connectSocket(sockfd, (struct sockaddr*)&serverAddr, addrLen) < 0) {
        perror("connect");
        return -1;
    }

    // Set up the timeout
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    // Simulate a network connection failure
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("setsockopt");
        return -1;
    }

    // Send a message
    char message[] = "Hello, world!";
    if (sendMessage(sockfd, message, sizeof(message)) < 0) {
        perror("send");
        return -1;
    }

    // Receive a message
    if (receiveMessage(sockfd, buffer, sizeof(buffer)) < 0) {
        perror("recv");
        return -1;
    }

    printf("Received: %s\n", buffer);

    return 0;
}