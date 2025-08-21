//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        printf("Usage: %s hostname\n", argv[0]);
        return 1;
    }

    // Create a socket
    int socket_fd;
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("Failed to create socket\n");
        return 1;
    }

    // Set socket options
    int option = 1;
    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    // Create a struct for address information
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr(argv[1]);
    address.sin_port = htons(PORT);

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        printf("Failed to connect to server\n");
        return 1;
    }

    // Receive data from the server
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(socket_fd, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        printf("Failed to receive data from server\n");
        return 1;
    }
    printf("Received message: %s\n", buffer);

    // Send data to the server
    char message[256];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    // Send the message to the server
    if (send(socket_fd, message, strlen(message), 0) == -1) {
        printf("Failed to send data to server\n");
        return 1;
    }

    // Close the socket
    close(socket_fd);

    return 0;
}