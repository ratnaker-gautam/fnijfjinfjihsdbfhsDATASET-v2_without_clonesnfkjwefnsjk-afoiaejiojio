//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int opt = 1;

    // Set socket options
    if (setsockopt(0, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    // Create socket
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(80);

    // Bind socket
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen on socket
    if (listen(listen_socket, 10) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept client connection
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, sizeof(client_addr))) == -1) {
            perror("accept");
            exit(1);
        }

        // Get server address
        getpeername(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Connect to server
        if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("connect");
            exit(1);
        }

        // Send request to server
        send(client_socket, "GET / HTTP/1.1\r\nHost: ", 28, 0);
        send(client_socket, "Connection: close\r\n\r\n", 24, 0);

        // Receive response from server
        while ((bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
            send(0, buffer, bytes_received, 0);
        }

        // Close connections
        close(client_socket);
    }

    return 0;
}