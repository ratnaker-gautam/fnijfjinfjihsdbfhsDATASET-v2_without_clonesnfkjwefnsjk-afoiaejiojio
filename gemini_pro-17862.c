//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

void handle_client(int client_sock) {
    char buf[BUF_SIZE];
    int nread;

    while ((nread = read(client_sock, buf, BUF_SIZE)) > 0) {
        buf[nread] = '\0';
        printf("Received message: %s\n", buf);

        // Echo the message back to the client
        write(client_sock, buf, nread);
    }

    if (nread == 0) {
        printf("Client disconnected\n");
    } else {
        perror("Error reading from client");
    }

    close(client_sock);
}

int main() {
    int sockfd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("Error listening for connections");
        return EXIT_FAILURE;
    }

    printf("Chat server listening on port 5000\n");

    while (1) {
        // Accept an incoming connection
        client_addr_len = sizeof(client_addr);
        client_sock = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_sock == -1) {
            perror("Error accepting connection");
        } else {
            printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            handle_client(client_sock);
        }
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}