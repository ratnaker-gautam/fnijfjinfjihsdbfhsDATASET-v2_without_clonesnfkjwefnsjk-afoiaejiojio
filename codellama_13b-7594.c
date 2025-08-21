//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024] = {0};

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        perror("socket failed");
        exit(1);
    }

    // Setup the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    listen(server_fd, 3);

    // Accept incoming connections
    while (1) {
        printf("Waiting for incoming connections...\n");
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(1);
        }
        printf("Connection accepted\n");

        // Read the incoming message
        read(client_fd, buffer, 1024);
        printf("Received message: %s\n", buffer);

        // Send the response
        strcpy(buffer, "Hello, client!");
        write(client_fd, buffer, strlen(buffer));
        close(client_fd);
    }
    return 0;
}