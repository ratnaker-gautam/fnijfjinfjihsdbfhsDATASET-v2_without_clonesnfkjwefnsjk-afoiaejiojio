//Falcon2-11B DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_MESSAGE_LENGTH 256
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[MAX_MESSAGE_LENGTH];
    char message[MAX_MESSAGE_LENGTH];

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error("Failed to create socket");
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("Failed to bind to the address");
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) == -1) {
        error("Failed to listen");
    }

    while (1) {
        // Accept a new connection
        addr_size = sizeof(client_addr);
        if ((new_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addr_size)) == -1) {
            error("Failed to accept connection");
        }

        // Receive the message from the client
        printf("Received message from client: ");
        read(new_socket, buffer, MAX_MESSAGE_LENGTH);
        printf("%s", buffer);

        // Echo the message back to the client
        printf("Echoing message back to client: ");
        write(new_socket, buffer, MAX_MESSAGE_LENGTH);

        // Close the connection
        close(new_socket);
    }

    return 0;
}