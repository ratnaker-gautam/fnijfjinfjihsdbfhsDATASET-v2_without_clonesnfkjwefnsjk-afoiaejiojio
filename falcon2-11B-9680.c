//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Initialize socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error: Failed to create socket");
        return 1;
    }

    // Initialize server address structure
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error: Failed to bind socket");
        return 1;
    }

    // Start listening for incoming connections
    listen(sockfd, 5);
    printf("Listening for connections...\n");

    // Accept incoming connection
    struct sockaddr_in cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    int clientfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (clientfd < 0) {
        perror("Error: Failed to accept connection");
        return 1;
    }
    printf("Connected to client: %s\n", inet_ntoa(cli_addr.sin_addr));

    // Receive message from client
    char buf[256];
    recv(clientfd, buf, sizeof(buf), 0);
    printf("Received message from client: %s\n", buf);

    // Calculate Fibonacci sequence
    int fib = 0;
    int i = 0;
    while (i < 10) {
        fib += fib;
        i++;
    }
    printf("Fibonacci sequence: %d\n", fib);

    // Send Fibonacci sequence back to client
    send(clientfd, &fib, sizeof(fib), 0);
    printf("Sent Fibonacci sequence back to client\n");

    // Close client socket
    close(clientfd);
    printf("Client connection closed\n");

    // Clean up and exit
    close(sockfd);
    return 0;
}