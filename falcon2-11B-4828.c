//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd, port;
    struct sockaddr_in listen_addr, client_addr;
    int addrlen;
    char buffer[1024];

    // Create a socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(8080);

    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("Error binding to port");
        exit(1);
    }

    // Listen for incoming connections
    listen(listen_fd, 5);

    while (1) {
        // Accept a new connection
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_fd < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        // Read the request from the client
        int num_bytes = recv(conn_fd, buffer, sizeof(buffer), 0);
        if (num_bytes <= 0) {
            perror("Error reading request");
            exit(1);
        }

        printf("Client: %s\n", buffer);

        // Send a response to the client
        send(conn_fd, "HTTP/1.1 200 OK\r\n\r\n", strlen("HTTP/1.1 200 OK\r\n\r\n"), 0);

        // Read the response from the server
        num_bytes = recv(conn_fd, buffer, sizeof(buffer), 0);
        if (num_bytes <= 0) {
            perror("Error reading response");
            exit(1);
        }

        printf("Server: %s\n", buffer);

        // Send the response back to the client
        send(conn_fd, buffer, num_bytes, 0);

        // Close the connection
        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}