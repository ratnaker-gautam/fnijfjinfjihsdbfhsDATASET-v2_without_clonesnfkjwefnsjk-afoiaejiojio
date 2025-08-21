//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: systematic
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SOCKET_SIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the socket
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(80);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    int result = connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (result < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a request
    char request[MAX_SOCKET_SIZE] = "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n";
    send(sockfd, request, strlen(request), 0);

    // Receive the response
    char response[MAX_SOCKET_SIZE];
    int bytesReceived = recv(sockfd, response, MAX_SOCKET_SIZE, 0);
    if (bytesReceived < 0) {
        perror("Error receiving response");
        exit(1);
    }

    // Close the socket
    close(sockfd);

    printf("Received %d bytes of response:\n%s\n", bytesReceived, response);

    return 0;
}