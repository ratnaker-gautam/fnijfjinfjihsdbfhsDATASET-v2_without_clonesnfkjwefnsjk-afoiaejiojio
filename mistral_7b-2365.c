//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: brave
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAXLINE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAXLINE] = {0};
    char response[MAXLINE] = {0};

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

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        error("listen");
    }

    printf("Chat Server started on port %d\n", PORT);

    while (true) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0) {
            error("accept");
        }

        printf("New client connected: %s:%d\n",
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Read message from client
        valread = read(new_socket, buffer, MAXLINE);
        if (valread == 0) {
            // No more data was read, so close the connection
            close(new_socket);
            printf("Client disconnected\n");
            continue;
        }

        // Send response to client
        strcpy(response, "You said: ");
        strcat(response, buffer);
        send(new_socket, response, strlen(response), 0);

        printf("Message from client: %s\n", buffer);
    }

    return 0;
}