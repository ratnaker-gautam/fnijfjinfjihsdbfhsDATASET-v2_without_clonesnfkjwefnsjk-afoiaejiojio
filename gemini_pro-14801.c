//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>

#define PORT 8080
#define MAX_CONNECTIONS 10

typedef struct {
    int fd;
    bool is_reading;
    char buffer[1024];
    size_t buffer_len;
} client_t;

client_t clients[MAX_CONNECTIONS];

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    struct pollfd fds[MAX_CONNECTIONS + 1];
    fds[0].fd = server_socket;
    fds[0].events = POLLIN;
    for (int i = 1; i <= MAX_CONNECTIONS; i++) {
        fds[i].fd = -1;
        fds[i].events = 0;
    }

    while (true) {
        int num_fds = poll(fds, MAX_CONNECTIONS + 1, -1);
        if (num_fds == -1) {
            perror("poll");
            return EXIT_FAILURE;
        }

        // Check for new connections
        if (fds[0].revents & POLLIN) {
            struct sockaddr_in client_address;
            socklen_t client_address_len = sizeof(client_address);
            int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
            if (client_socket == -1) {
                perror("accept");
                continue;
            }

            // Set client socket to non-blocking
            int flags = fcntl(client_socket, F_GETFL, 0);
            if (flags == -1) {
                perror("fcntl");
                continue;
            }
            if (fcntl(client_socket, F_SETFL, flags | O_NONBLOCK) == -1) {
                perror("fcntl");
                continue;
            }

            // Find an empty slot for the new client
            int empty_slot = -1;
            for (int i = 1; i <= MAX_CONNECTIONS; i++) {
                if (fds[i].fd == -1) {
                    empty_slot = i;
                    break;
                }
            }

            if (empty_slot == -1) {
                // Too many clients, close the new connection
                close(client_socket);
                continue;
            }

            // Add the new client to the poll set
            fds[empty_slot].fd = client_socket;
            fds[empty_slot].events = POLLIN;
            clients[empty_slot - 1].fd = client_socket;
            clients[empty_slot - 1].is_reading = true;
            clients[empty_slot - 1].buffer_len = 0;
        }

        // Check for data from clients
        for (int i = 1; i <= MAX_CONNECTIONS; i++) {
            if (fds[i].fd == -1) {
                continue;
            }

            if (fds[i].revents & POLLIN) {
                // Read data from client
                ssize_t bytes_read = read(fds[i].fd, clients[i - 1].buffer + clients[i - 1].buffer_len, sizeof(clients[i - 1].buffer) - clients[i - 1].buffer_len);
                if (bytes_read == -1) {
                    perror("read");
                    close(fds[i].fd);
                    fds[i].fd = -1;
                    fds[i].events = 0;
                    continue;
                } else if (bytes_read == 0) {
                    // Client closed connection
                    close(fds[i].fd);
                    fds[i].fd = -1;
                    fds[i].events = 0;
                    continue;
                }

                // Update buffer length
                clients[i - 1].buffer_len += bytes_read;

                // Check if we have a complete message
                if (clients[i - 1].buffer_len >= 4) {
                    // Parse temperature from message
                    float temperature = *(float *)clients[i - 1].buffer;

                    // Print temperature
                    printf("Received temperature: %.2f\n", temperature);

                    // Clear buffer
                    clients[i - 1].buffer_len = 0;
                }
            }
        }
    }

    // Close server socket
    close(server_socket);

    return EXIT_SUCCESS;
}