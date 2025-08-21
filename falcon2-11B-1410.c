//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define SERVER_HOST "localhost"
#define SERVER_PORT 110

// Function to handle the connection
void handle_connection(int socket_fd) {
    int buffer_size = 1024;
    char buffer[buffer_size];
    int bytes_read;

    // Receive the server's greeting message
    printf("Receiving greeting message...\n");
    bytes_read = recv(socket_fd, buffer, buffer_size, 0);
    if (bytes_read < 0) {
        perror("Error receiving greeting message");
        exit(1);
    }
    printf("Received greeting message: %s\n", buffer);

    // Send a POP3 command to the server
    printf("Sending command: 'USER username password'\n");
    snprintf(buffer, buffer_size, "USER username password\r\n");
    bytes_read = send(socket_fd, buffer, strlen(buffer), 0);
    if (bytes_read < 0) {
        perror("Error sending command");
        exit(1);
    }

    // Receive the server's response to the command
    printf("Receiving response...\n");
    bytes_read = recv(socket_fd, buffer, buffer_size, 0);
    if (bytes_read < 0) {
        perror("Error receiving response");
        exit(1);
    }
    printf("Received response: %s\n", buffer);

    // Close the connection
    close(socket_fd);
}

int main() {
    int socket_fd;
    struct sockaddr_in server_addr;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_HOST);

    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    handle_connection(socket_fd);

    return 0;
}