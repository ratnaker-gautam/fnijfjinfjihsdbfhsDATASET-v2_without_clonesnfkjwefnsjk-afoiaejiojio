//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int server_fd, client_fd, numbytes;
    struct sockaddr_in server_addr, client_addr;
    char message[100];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    // Bind socket to server address
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding to address");
        exit(1);
    }

    // Listen for incoming connections
    listen(server_fd, 5);
    printf("Listening for incoming connections...\n");

    // Accept incoming connection
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&numbytes);
    if (client_fd < 0) {
        perror("Error accepting connection");
        exit(1);
    }
    printf("Connected to client!\n");

    // Receive message from client
    recv(client_fd, message, sizeof(message), 0);
    printf("Received message: %s\n", message);

    // Send message back to client
    send(client_fd, message, sizeof(message), 0);
    printf("Sent message back to client!\n");

    // Close socket
    close(client_fd);
    close(server_fd);

    return 0;
}