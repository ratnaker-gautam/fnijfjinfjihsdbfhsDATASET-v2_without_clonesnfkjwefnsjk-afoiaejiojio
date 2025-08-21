//MISTRAL-7B DATASET v1.0 Category: Chat server ; Style: energetic
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUFFER 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char const *argv[]) {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER] = {0};

    // Create a socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Attach socket to the specified port 
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        error("setsockopt");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        error("listen");
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0) {
            error("accept");
        }

        printf("New client connected: %s:%d\n",
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Receive messages from the client
        while (1) {
            ssize_t read_size;

            // Read data from the client
            read_size = recv(new_socket, buffer, MAX_BUFFER, 0);
            if (read_size < 0) {
                error("recv failed");
            } else if (read_size == 0) {
                printf("Client disconnected\n");
                break;
            }

            // Print the received message and send a response
            printf("Received message: %s\n", buffer);
            send(new_socket, buffer, strlen(buffer), 0);
        }

        close(new_socket);
    }

    close(server_fd);
    return 0;
}