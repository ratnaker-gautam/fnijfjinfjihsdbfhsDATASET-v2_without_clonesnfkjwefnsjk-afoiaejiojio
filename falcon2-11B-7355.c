//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>

// Client code

int main() {
    int socket_fd, n;
    struct sockaddr_in server_addr;

    // Create a socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting");
        return 1;
    }

    char buffer[1024];

    // Send message
    sprintf(buffer, "Hello, server!\n");
    if (send(socket_fd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending message");
        return 1;
    }

    // Receive and print response
    n = recv(socket_fd, buffer, 1024, 0);
    if (n < 0) {
        perror("Error receiving response");
        return 1;
    }

    printf("Received: %s\n", buffer);

    // Close socket
    close(socket_fd);

    return 0;
}