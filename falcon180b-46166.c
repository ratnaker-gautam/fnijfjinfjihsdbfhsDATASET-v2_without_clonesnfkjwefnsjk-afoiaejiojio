//Falcon-180B DATASET v1.0 Category: Networking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

// Function prototypes
int create_socket(int port);
void error_handling(char* message);

int main(int argc, char* argv[]) {
    int server_socket, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket
    server_socket = create_socket(8080);

    // Bind the socket to an address and port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr*)&address, sizeof(address)) < 0) {
        error_handling("bind failed");
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        error_handling("listen");
    }

    while (1) {
        // Accept a new connection
        new_socket = accept(server_socket, (struct sockaddr*)&address, (socklen_t*)&addrlen);

        if (new_socket < 0) {
            error_handling("accept");
        }

        printf("New connection from %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Send welcome message to client
        send(new_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive message from client
        char buffer[BUFFER_SIZE];
        int bytes_received = recv(new_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            error_handling("recv");
        }

        // Echo message back to client
        send(new_socket, buffer, bytes_received, 0);

        // Close connection
        close(new_socket);
    }

    return 0;
}

int create_socket(int port) {
    int socket_fd;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd == -1) {
        error_handling("socket failed");
    }

    return socket_fd;
}

void error_handling(char* message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}