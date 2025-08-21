//GEMINI-pro DATASET v1.0 Category: Networking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {

    int socket_fd;
    struct sockaddr_in server_address;
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Create a socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send a message to the server
    const char *message = "Hello, world!";
    int bytes_sent = send(socket_fd, message, strlen(message), 0);
    if (bytes_sent == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive a message from the server
    memset(buffer, 0, BUFFER_SIZE);
    bytes_received = recv(socket_fd, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the message from the server
    printf("Received from server: %s\n", buffer);

    // Clean up
    close(socket_fd);

    return EXIT_SUCCESS;
}