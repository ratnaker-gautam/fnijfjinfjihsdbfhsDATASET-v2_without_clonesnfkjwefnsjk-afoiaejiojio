//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: relaxed
// Chat Server Example Program

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int server_socket;
    struct sockaddr_in server_address;
    struct sockaddr_in client_address;
    int client_socket;
    int addrlen = sizeof(client_address);
    int port = 5000;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Create server address struct
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);

    // Bind server socket to local address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept incoming connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Receive data from client
        char buffer[256];
        if (recv(client_socket, buffer, sizeof(buffer), 0) == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        // Send data back to client
        if (send(client_socket, buffer, sizeof(buffer), 0) == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        // Close connection
        if (close(client_socket) == -1) {
            perror("close");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}