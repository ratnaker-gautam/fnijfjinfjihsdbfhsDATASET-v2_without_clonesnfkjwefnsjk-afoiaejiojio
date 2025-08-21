//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        conn_fd = accept(listen_fd, (struct sockaddr *)&client, &client_len);
        if (conn_fd < 0) {
            perror("Accept failed");
            continue;
        }

        // Check if the client is trying to connect to port 8080
        if (ntohs(client.sin_port) != PORT) {
            printf("Blocking incoming connection from %s on port %d...\n",
                   inet_ntoa(client.sin_addr), ntohs(client.sin_port));
            close(conn_fd);
            continue;
        }

        // Allow the connection to proceed
        printf("Connection allowed from %s on port %d...\n",
               inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Read and write data to the client
        read(conn_fd, buffer, 256);
        write(conn_fd, "Hello, client!", 13);

        // Close the connection
        close(conn_fd);
    }

    return 0;
}