//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
    // Create a socket
    int server_fd, client_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(server_addr);

    // Create the socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    listen(server_fd, 5);

    while (1) {
        // Accept the connection
        conn_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (conn_fd < 0) {
            perror("accept");
            exit(1);
        }

        // Receive the message from the client
        char buffer[256];
        recv(conn_fd, buffer, sizeof(buffer), 0);

        // Print the message
        printf("%s\n", buffer);

        // Send a response back to the client
        send(conn_fd, "Hello from the server!", sizeof("Hello from the server!"), 0);

        // Close the connection
        close(conn_fd);
    }

    return 0;
}