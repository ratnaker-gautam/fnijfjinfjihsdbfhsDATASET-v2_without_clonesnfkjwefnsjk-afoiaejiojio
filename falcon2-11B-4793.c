//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <sys/socket.h>
#include <string.h>
#include <netdb.h>
#include <pthread.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define PORT 5000
#define SOCKET_NAME "0.0.0.0"
#define BACKLOG 5

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Prepare the sockaddr_in structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SOCKET_NAME);
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding to address\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(socket_fd, BACKLOG) == -1) {
        printf("Error listening for connections\n");
        return 1;
    }

    // Accept incoming connections
    while (1) {
        int client_fd = accept(socket_fd, NULL, NULL);
        if (client_fd == -1) {
            printf("Error accepting connection\n");
            return 1;
        }

        // Receive the data from the client
        char buffer[BUFFER_SIZE];
        int bytes_received = recv(client_fd, buffer, BUFFER_SIZE, 0);
        if (bytes_received == -1) {
            printf("Error receiving data from client\n");
            close(client_fd);
            continue;
        }

        // Print the received data
        printf("Received data from client: %s\n", buffer);

        // Close the client socket
        close(client_fd);
    }

    return 0;
}