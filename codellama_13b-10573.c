//Code Llama-13B DATASET v1.0 Category: Networking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port 8080...\n");

    // Accept an incoming connection
    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_fd == -1) {
        perror("accept");
        exit(1);
    }

    // Receive data from the client
    if (recv(new_fd, buffer, 255, 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the received data
    printf("Received: %s\n", buffer);

    // Send a response back to the client
    if (send(new_fd, "Hello, client!", 13, 0) == -1) {
        perror("send");
        exit(1);
    }

    // Close the connection
    if (close(new_fd) == -1) {
        perror("close");
        exit(1);
    }

    return 0;
}