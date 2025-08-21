//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <strings.h>

#define PORT 8080
#define MAX_MESSAGE_SIZE 1024

int main() {

    int socket_fd, bytes_read, bytes_written;
    struct sockaddr_in server_address;
    char message[MAX_MESSAGE_SIZE];

    // Create socket
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Connect to server
    if (connect(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send message
    strcpy(message, "Hello, World!");
    bytes_written = send(socket_fd, message, strlen(message), 0);
    if (bytes_written == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Read response
    memset(message, 0, sizeof(message));
    bytes_read = recv(socket_fd, message, sizeof(message), 0);
    if (bytes_read == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Close socket
    close(socket_fd);

    printf("Received message: %s\n", message);

    return 0;
}