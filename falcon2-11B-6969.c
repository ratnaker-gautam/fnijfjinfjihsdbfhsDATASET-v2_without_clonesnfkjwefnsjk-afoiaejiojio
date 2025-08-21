//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int listen_fd, conn_fd, n;
    struct sockaddr_in listen_addr, client_addr;
    char buffer[1024];

    // Create a socket for listening
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Create an address for the server
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(80);

    // Bind the socket to the address
    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("Bind failed");
        return 1;
    }

    // Listen for incoming connections
    listen(listen_fd, 5);

    // Accept the incoming connection
    conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, (socklen_t*)&n);
    if (conn_fd < 0) {
        perror("Accept failed");
        return 1;
    }

    // Send a response back to the client
    printf("Proxy server listening on port %d\n", ntohs(client_addr.sin_port));

    // Keep listening for data from the client
    while ((n = recv(conn_fd, buffer, sizeof(buffer), 0)) > 0) {
        // Send the data to the server
        write(STDOUT_FILENO, buffer, n);
    }

    // Close the connection to the client
    close(conn_fd);

    return 0;
}