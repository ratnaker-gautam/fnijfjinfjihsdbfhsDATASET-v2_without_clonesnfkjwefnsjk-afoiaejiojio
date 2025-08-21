//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        return 1;
    }

    // Create a struct sockaddr_in
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8888);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Waiting for incoming connections...\n");

    // Accept a connection
    struct sockaddr_in clientAddr;
    socklen_t addrlen = sizeof(clientAddr);
    int clientfd = accept(sockfd, (struct sockaddr *)&clientAddr, &addrlen);
    if (clientfd < 0) {
        perror("accept failed");
        return 1;
    }

    // Receive data from the client
    char buffer[1024];
    int n = recv(clientfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv failed");
        close(clientfd);
        return 1;
    }
    printf("Received %d bytes from client: %s\n", n, buffer);

    // Send data back to the client
    send(clientfd, buffer, n, 0);
    printf("Sent %d bytes back to client\n", n);

    // Close the connection
    close(clientfd);

    return 0;
}