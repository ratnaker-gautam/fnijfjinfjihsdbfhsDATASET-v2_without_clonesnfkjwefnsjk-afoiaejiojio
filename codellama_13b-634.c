//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_LEN 256

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char message[MAX_MSG_LEN];

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the message from the client
        if (read(client_fd, message, MAX_MSG_LEN) < 0) {
            perror("read failed");
            exit(1);
        }

        // Print the message
        printf("Client %s: %s\n", inet_ntoa(client_addr.sin_addr), message);

        // Send a response back to the client
        if (write(client_fd, "Hello, client!", 14) < 0) {
            perror("write failed");
            exit(1);
        }

        // Close the client connection
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}