//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 8080

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in client_addr, listen_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the listening address
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(PORT);

    // Bind the listening socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (conn_fd < 0) {
            perror("accept failed");
            continue;
        }

        // Check if the client is trying to connect to port 8080
        if (client_addr.sin_port != htons(PORT)) {
            close(conn_fd);
            continue;
        }

        // Allow the connection to proceed
        printf("Connection accepted from IP %s, port %d\n",
               inet_ntoa(client_addr.sin_addr), client_addr.sin_port);

        // Read data from the client
        read(conn_fd, buffer, 256);

        // Print the received data
        printf("Received data: %s\n", buffer);

        // Close the connection
        close(conn_fd);
    }

    return 0;
}