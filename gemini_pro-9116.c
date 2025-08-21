//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAXLINE 1024

int main() {
    // Create the socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Define the server address.
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server.
    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send data to the server.
    char *message = "Hello, world!\n";
    int n = send(sockfd, message, strlen(message), 0);
    if (n < 0) {
        perror("Error sending data to server");
        exit(1);
    }

    // Receive data from the server.
    char buffer[MAXLINE];
    n = recv(sockfd, buffer, MAXLINE, 0);
    if (n < 0) {
        perror("Error receiving data from server");
        exit(1);
    }

    // Print the data received from the server.
    printf("Received from server: %s\n", buffer);

    // Close the socket.
    close(sockfd);

    return 0;
}