//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    // Create a TCP socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Create an INADDR_ANY address for the socket
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    int bind_result = bind(socket_fd, (struct sockaddr *)&address, sizeof(address));
    if (bind_result < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    int listen_result = listen(socket_fd, 5);
    if (listen_result < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("Listening on port %d\n", PORT);

    // Accept a new connection
    struct sockaddr_in client_address;
    socklen_t client_address_size = sizeof(client_address);
    int client_fd = accept(socket_fd, (struct sockaddr *)&client_address, &client_address_size);
    if (client_fd < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Read data from the client
    char buffer[1024];
    int bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("Recv failed");
        exit(1);
    }

    // Print the received data
    printf("Received: %s\n", buffer);

    // Close the connection
    close(client_fd);
    close(socket_fd);

    return 0;
}