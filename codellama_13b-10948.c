//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: enthusiastic
// A unique C TCP/IP Programming example program in an enthusiastic style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Setup the socket address structure
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept an incoming connection
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    int client_sock = accept(sock, (struct sockaddr *)&client_address, &client_len);
    if (client_sock < 0) {
        perror("Error accepting incoming connection");
        exit(1);
    }

    // Send a message to the client
    char buffer[1024];
    strcpy(buffer, "Hello, client! Welcome to my server.\n");
    if (send(client_sock, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending message to client");
        exit(1);
    }

    // Receive a message from the client
    if (recv(client_sock, buffer, 1024, 0) < 0) {
        perror("Error receiving message from client");
        exit(1);
    }

    // Print the message from the client
    printf("Received message from client: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}