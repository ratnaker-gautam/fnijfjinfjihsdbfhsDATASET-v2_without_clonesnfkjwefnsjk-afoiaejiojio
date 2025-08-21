//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: interoperable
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

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error("socket failed");

    // Set options on the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt)))
        error("setsockopt");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        error("bind failed");

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0)
        error("listen");

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0)
            error("accept");

        printf("New connection from %s:%d\n",
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Receive data from the client
        ssize_t read_size;
        while ((read_size = recv(new_socket, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received: %s\n", buffer);
            // Send data back to the client
            send(new_socket, buffer, read_size, 0);
        }

        // Close the connection
        close(new_socket);
        printf("Connection closed\n");
    }

    return 0;
}