//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: minimalist
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>

// Client Socket Address Structure
struct sockaddr_in client_addr;

// Server Socket Address Structure
struct sockaddr_in server_addr;

int main(int argc, char *argv[]) {
    int sockfd; // Client Socket
    int addrlen; // Address Length

    // Server Socket
    int server_fd;
    int port = 12345; // Server Port
    int optval = 1; // TCP_NODELAY option

    // Create Socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Server Socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

    // Set Reuse Address Option
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Configure Server Address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind Server Socket
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for Incoming Connections
    listen(server_fd, 5);

    printf("Server Listening...\n");

    while (1) {
        // Accept Client Connection
        sockfd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (sockfd == -1) {
            perror("accept");
            continue;
        }

        printf("Client Connected: %s\n", inet_ntoa(client_addr.sin_addr));

        // Receive Data from Client
        char buffer[1024];
        int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
        if (bytes_received == -1) {
            perror("recv");
            continue;
        }

        // Send Data to Client
        send(sockfd, "Hello, Client!", strlen("Hello, Client!"), 0);

        printf("Data Received: %s\n", buffer);

        // Close Socket
        close(sockfd);
    }

    return 0;
}