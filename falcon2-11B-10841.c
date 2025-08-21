//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUF_SIZE 1024
#define PORT 8080

int main() {
    // Create a socket for the server
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return -1;
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        printf("Error listening on socket\n");
        return -1;
    }

    printf("Server is running on port %d\n", PORT);

    // Accept connections from clients
    while (1) {
        int client_fd;
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        // Accept a new connection
        client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd == -1) {
            printf("Error accepting connection\n");
            return -1;
        }

        // Read message from client
        char buf[MAX_BUF_SIZE];
        int len = read(client_fd, buf, MAX_BUF_SIZE);
        if (len <= 0) {
            printf("Error reading from client\n");
            return -1;
        }

        // Print message from client
        printf("Client: %s\n", buf);

        // Send response to client
        write(client_fd, "Hello, lover!\n", strlen("Hello, lover!"));
        if (write(client_fd, "I love you!\n", strlen("I love you!")) < 0) {
            printf("Error writing to client\n");
            return -1;
        }

        // Close connection with client
        close(client_fd);
    }

    return 0;
}