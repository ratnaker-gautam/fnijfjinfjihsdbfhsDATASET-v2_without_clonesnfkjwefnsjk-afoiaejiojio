//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_fd < 0) {
        perror("socket failed");
        return 1;
    }

    // Set up the server address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address and port
    if (bind(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    int backlog = 5;
    if (listen(socket_fd, backlog) < 0) {
        perror("listen failed");
        return 1;
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_fd = accept(socket_fd, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_fd < 0) {
        perror("accept failed");
        return 1;
    }

    // Send the client an echo message
    char message[1024];
    int num_bytes = recvfrom(client_fd, message, sizeof(message), 0, (struct sockaddr*)&client_addr, &client_addr_len);
    if (num_bytes < 0) {
        perror("recvfrom failed");
        return 1;
    }
    printf("Received message from %s: %s\n", inet_ntoa(client_addr.sin_addr), message);

    // Send the client an echo message
    sprintf(message, "Echo: %s", message);
    if (sendto(client_fd, message, strlen(message), 0, (struct sockaddr*)&client_addr, client_addr_len) < 0) {
        perror("sendto failed");
        return 1;
    }

    // Close the client connection
    close(client_fd);
    return 0;
}