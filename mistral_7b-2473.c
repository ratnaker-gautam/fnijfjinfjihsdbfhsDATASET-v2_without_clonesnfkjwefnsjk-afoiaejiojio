//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define SERVER_ADDRESS "127.0.0.1"

int main() {
    int sockfd, new_sockfd, read_size;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 3);

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Accepted connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive data from the client
        read_size = recv(new_sockfd, buffer, BUFFER_SIZE, 0);
        if (read_size <= 0) {
            perror("recv failed");
            close(new_sockfd);
            continue;
        }

        // Process the received data
        printf("Received %d bytes: %s\n", read_size, buffer);

        // Send a response back to the client
        const char *response = "Hello, Client!";
        send(new_sockfd, response, strlen(response), 0);

        // Close the connection
        close(new_sockfd);
    }

    return 0;
}