//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: complete
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error in creating socket");
        exit(1);
    }

    // Create a TCP/IP server
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error in binding socket");
        exit(1);
    }

    // Listen for incoming connections
    int listen_fd = listen(socket_fd, 3);
    if (listen_fd == -1) {
        perror("Error in listening");
        exit(1);
    }

    // Accept a new connection
    int client_socket_fd = accept(socket_fd, NULL, NULL);
    if (client_socket_fd == -1) {
        perror("Error in accepting connection");
        exit(1);
    }

    // Send data to the client
    send(client_socket_fd, "Hello, world!", 13, 0);

    // Receive data from the client
    char buffer[100];
    memset(buffer, 0, sizeof(buffer));
    recv(client_socket_fd, buffer, 100, 0);
    printf("Received data from client: %s\n", buffer);

    // Close the connection
    close(client_socket_fd);
    close(socket_fd);

    return 0;
}