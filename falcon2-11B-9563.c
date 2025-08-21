//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main() {

    // Create a TCP/IP socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket creation failed");
        return 1;
    }

    // Set socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval))) {
        perror("setsockopt");
        return 1;
    }

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval))) {
        perror("setsockopt");
        return 1;
    }

    // Create a server address struct
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    // Bind the server to the socket
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) == -1) {
        perror("listen");
        return 1;
    }

    printf("Server is listening on port 8888...\n");

    // Accept incoming connections
    while (1) {
        struct sockaddr_in client;
        socklen_t len = sizeof(client);
        int client_fd = accept(sockfd, (struct sockaddr *)&client, &len);
        if (client_fd == -1) {
            perror("accept");
            return 1;
        }

        // Receive data from client
        char buffer[256];
        int bytes_received = recv(client_fd, buffer, 255, 0);
        if (bytes_received == -1) {
            perror("recv");
            return 1;
        }

        // Calculate the transfer speed in kbps
        double bytes_sent = (double)bytes_received / 1000;
        printf("Received %d bytes from client (%f kbps)\n", bytes_received, bytes_sent);

        // Send a response to the client
        send(client_fd, "Hello, client!", 14, 0);

        // Close the client connection
        close(client_fd);
    }

    return 0;
}