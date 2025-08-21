//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buff[256];

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("Error listening for connections");
        return 1;
    }

    // Accept an incoming connection
    if ((port = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
        perror("Error accepting connection");
        return 1;
    }

    // Read data from the client
    read(port, buff, 256);
    printf("Received message from client: %s\n", buff);

    // Send a response back to the client
    char *message = "Thank you for connecting!";
    send(port, message, strlen(message), 0);

    // Close the socket
    close(port);
    close(sock);

    return 0;
}