//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: Ada Lovelace
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error opening socket");
        return 1;
    }

    // Set up the server's address structure
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);  // Use port 8080
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Bind the socket to the address structure
    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        close(sockfd);
        return 1;
    }

    // Set up the server to accept connections
    if (listen(sockfd, 1) < 0) {
        perror("Listen failed");
        close(sockfd);
        return 1;
    }

    // Accept a single connection
    int client_fd = accept(sockfd, NULL, NULL);
    if (client_fd < 0) {
        perror("Accept failed");
        close(sockfd);
        return 1;
    }

    // Receive data from the client
    char buf[1024];
    while (1) {
        int n = recv(client_fd, buf, sizeof(buf), 0);
        if (n <= 0) {
            perror("Recv failed");
            close(client_fd);
            close(sockfd);
            return 1;
        }
        printf("Received %d bytes: %s\n", n, buf);
    }

    close(client_fd);
    close(sockfd);
    return 0;
}