//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: Ken Thompson
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char const *argv[]) {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    if (argc != 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(1);
    }

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Set options on the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        error("setsockopt");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        error("listen");
    }

    printf("Server is running on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0) {
            error("accept");
        }

        // Read data from the client and print it out
        ssize_t read_size;
        while ((read_size = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
            printf("Received data: %s\n", buffer);
            send(new_socket, buffer, read_size, 0);
        }

        // Close the connection
        close(new_socket);
    }

    return 0;
}