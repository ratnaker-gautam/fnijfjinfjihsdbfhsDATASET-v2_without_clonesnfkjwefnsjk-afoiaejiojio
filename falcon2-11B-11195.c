//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>

#define MAX_BUFFER 1024

int main() {
    // Create a TCP socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Failed to create socket");
        return 1;
    }

    // Set up a server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8080);

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        return 1;
    }

    // Receive data from the client
    char buffer[MAX_BUFFER];
    int nbytes = recv(socket_fd, buffer, MAX_BUFFER, 0);
    if (nbytes < 0) {
        perror("Failed to receive data from client");
        return 1;
    }
    printf("Received: %s\n", buffer);

    // Send data to the client
    char response[MAX_BUFFER];
    snprintf(response, MAX_BUFFER, "Hello, client!\n");
    send(socket_fd, response, strlen(response), 0);
    printf("Sent: %s\n", response);

    // Close the socket
    close(socket_fd);

    return 0;
}