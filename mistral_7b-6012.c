//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: satisfied
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        error_handling("Socket creation error");
    }

    // Setting options on the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt))) {
        error_handling("Error setting socket options");
    }

    // Binding the socket to the IP address and port number
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_handling("Error binding socket");
    }

    // Listening for incoming connections
    listen(server_fd, 3);

    printf("Listening on port %d...\n", PORT);

    // Accepting an incoming connection
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
    if (new_socket < 0) {
        error_handling("Error accepting socket");
    }

    printf("Accepted connection from %s:%d\n",
           inet_ntoa(address.sin_addr), ntohs(address.sin_port));

    // Sending data to the client
    strcat(buffer, "Welcome to the server!\n");
    send(new_socket, buffer, strlen(buffer), 0);

    // Receiving data from the client
    int received = recv(new_socket, buffer, BUFFER_SIZE, 0);
    if (received > 0) {
        printf("Received %d bytes from client: %s\n", received, buffer);
    } else if (received < 0) {
        error_handling("Error receiving data from socket");
    }

    // Closing the connection
    close(new_socket);
    close(server_fd);

    printf("Connection closed\n");

    return 0;
}