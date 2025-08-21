//Falcon-180B DATASET v1.0 Category: Chat server ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main() {
    int fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket
    if ((fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Socket creation failed...\n");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt() failed...\n");
        exit(EXIT_FAILURE);
    }

    // Fill in the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the address to the socket
    if (bind(fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        printf("bind() failed...\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(fd, BACKLOG) < 0) {
        printf("listen() failed...\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            printf("accept() failed...\n");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Fork a new process to handle the connection
        if (fork() == 0) {
            // Child process: handle the connection
            close(fd);
            char buffer[BUFFER_SIZE];

            while (1) {
                // Read data from the client
                int bytes_received = recv(new_socket, buffer, BUFFER_SIZE, 0);

                if (bytes_received <= 0) {
                    break;
                }

                // Echo the data back to the client
                send(new_socket, buffer, bytes_received, 0);
            }

            close(new_socket);
            exit(EXIT_SUCCESS);
        } else {
            // Parent process: continue listening for new connections
            close(new_socket);
        }
    }

    return 0;
}