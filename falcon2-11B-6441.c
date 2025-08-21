//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

// Function to handle client connections
void handle_client(int socket, char *buffer) {
    while (1) {
        int n = read(socket, buffer, 1024);
        if (n == -1) {
            break;
        }
        printf("%s", buffer);
        write(socket, buffer, strlen(buffer));
    }
}

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        return 1;
    }

    // Create a server address struct
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Set the size of the server address struct
    int address_len = sizeof(server_address);

    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr *)&server_address, address_len) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for client connections
    if (listen(socket_fd, 5) == -1) {
        perror("listen");
        return 1;
    }

    while (1) {
        // Accept a client connection
        struct sockaddr_in client_address;
        socklen_t client_len = sizeof(client_address);
        int client_fd = accept(socket_fd, (struct sockaddr *)&client_address, &client_len);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        // Handle the client connection
        char buffer[1024];
        handle_client(client_fd, buffer);

        // Close the client connection
        close(client_fd);
    }

    return 0;
}