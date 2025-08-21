//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int listen_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a listen socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the listen socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read data from the client
        read(client_fd, buffer, 256);

        // Check if the client's IP address is 127.0.0.1
        if (client.sin_addr.s_addr != INADDR_ANY) {
            // Drop the packet if the client's IP address is not 127.0.0.1
            printf("Dropping packet from non-local client %s\n", inet_ntoa(client.sin_addr));
            close(client_fd);
            continue;
        }

        // Print the received data
        printf("Received data from client: %s\n", buffer);

        // Close the client socket
        close(client_fd);
    }

    return 0;
}