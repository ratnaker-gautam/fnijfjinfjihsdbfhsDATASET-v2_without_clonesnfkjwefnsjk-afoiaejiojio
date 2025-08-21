//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: recursive
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void echo_server(int client_fd) {
    char buffer[BUFFER_SIZE];
    int read_size;

    while ((read_size = recv(client_fd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Received: %s", buffer);

        // Recursive call to echo the data back to the client
        if (fork() == 0) {
            send(client_fd, buffer, read_size, 0);
            close(client_fd);
            exit(0);
        }

        memset(buffer, 0, BUFFER_SIZE);
    }

    if (read_size == 0) {
        printf("Client disconnected\n");
        close(client_fd);
    } else if (read_size < 0) {
        perror("recv failed");
        close(client_fd);
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (true) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n",
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Fork a new process to handle the client request
        if (fork() == 0) {
            echo_server(new_socket);
            close(new_socket);
            exit(0);
        }

        close(new_socket);
    }

    return 0;
}