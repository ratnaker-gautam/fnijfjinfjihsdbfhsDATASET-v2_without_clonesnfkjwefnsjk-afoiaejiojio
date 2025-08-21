//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main() {
    int server_fd, new_socket1, new_socket2;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("Socket failed");
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error_handling("Set socket options failed");
    }

    // Address family and port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_handling("Bind failed");
    }

    // Listening for incoming connections
    if (listen(server_fd, 2) < 0) {
        error_handling("Listen failed");
    }
    
    printf("Server listening on port %d...\n", PORT);

    // Accepting two clients
    if ((new_socket1 = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        error_handling("Accept failed");
    }
    printf("Client 1 connected\n");

    if ((new_socket2 = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        error_handling("Accept failed");
    }
    printf("Client 2 connected\n");

    // Communication loop
    while (1) {
        int valread;

        // Read from client 1 and send to client 2
        valread = read(new_socket1, buffer, BUFFER_SIZE);
        if (valread <= 0) {
            printf("Client 1 disconnected\n");
            break;
        }
        printf("Client 1: %s\n", buffer);
        send(new_socket2, buffer, valread, 0);
        memset(buffer, 0, BUFFER_SIZE); // Clear buffer

        // Read from client 2 and send to client 1
        valread = read(new_socket2, buffer, BUFFER_SIZE);
        if (valread <= 0) {
            printf("Client 2 disconnected\n");
            break;
        }
        printf("Client 2: %s\n", buffer);
        send(new_socket1, buffer, valread, 0);
        memset(buffer, 0, BUFFER_SIZE); // Clear buffer
    }

    close(new_socket1);
    close(new_socket2);
    close(server_fd);
    return 0;
}