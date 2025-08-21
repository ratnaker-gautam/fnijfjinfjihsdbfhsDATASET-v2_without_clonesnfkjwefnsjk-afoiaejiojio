//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int temperature = 25;  // Default temperature
    while (1) {
        int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
        if (bytes_read <= 0) {
            break; // Client disconnected
        }

        buffer[bytes_read] = '\0';
        if (strcmp(buffer, "GET") == 0) {
            sprintf(buffer, "Current temperature: %d°C\n", temperature);
            write(client_socket, buffer, strlen(buffer));
        } else if (strncmp(buffer, "SET ", 4) == 0) {
            temperature = atoi(buffer + 4);
            sprintf(buffer, "Temperature set to %d°C\n", temperature);
            write(client_socket, buffer, strlen(buffer));
        } else {
            sprintf(buffer, "Unknown command\n");
            write(client_socket, buffer, strlen(buffer));
        }
    }
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, BACKLOG) < 0) {
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Temperature monitor server is running on port %d...\n", PORT);

    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept failed");
            continue;
        }

        printf("New client connected\n");
        if (!fork()) { // In the child process
            close(server_fd); // Close the listening socket
            handle_client(client_socket);
            exit(0);
        }
        close(client_socket); // Parent process closes the socket
    }
    return 0;
}