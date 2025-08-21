//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: thoughtful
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

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Configure the address and port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, 3);

    printf("Listening on port %d...\n", PORT);

    while (true) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n",
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Fork a new process for the new connection
        pid_t pid = fork();

        if (pid == 0) {
            // Child process handles the new connection

            close(server_fd); // Close the listening socket

            char client_message[BUFFER_SIZE] = {0};
            int read_size;

            // Read messages from the client until they close the connection
            while ((read_size = recv(new_socket, client_message, BUFFER_SIZE,
                                    MSG_DONTWAIT)) > 0) {
                printf("Received message: %s\n", client_message);
                send(new_socket, client_message, strlen(client_message), 0);
            }

            // Close the socket when the connection is closed
            close(new_socket);

            exit(EXIT_SUCCESS);
        } else {
            // Parent process accepts another connection
            close(new_socket);
        }
    }

    return EXIT_SUCCESS;
}