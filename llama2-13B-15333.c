//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock_client, sock_server;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create the socket
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock_client, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    printf("Sending message from client... ");
    send(sock_client, "Hello, server!", 13, 0);
    printf("Done\n");

    // Receive a message from the server
    printf("Receiving message from server... ");
    recv(sock_client, buffer, BUFFER_SIZE, 0);
    printf("%s\n", buffer);

    // Close the socket
    close(sock_client);

    // Create a new socket for the server
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the server socket to the address and port
    if (bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock_server, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    client_len = sizeof(client_addr);
    if (accept(sock_server, (struct sockaddr *)&client_addr, &client_len) < 0) {
        perror("Error accepting incoming connection");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the client
    printf("Receiving message from client... ");
    recv(sock_server, buffer, BUFFER_SIZE, 0);
    printf("%s\n", buffer);

    // Send a message back to the client
    printf("Sending message to client... ");
    send(sock_server, "Hello, client!", 13, 0);
    printf("Done\n");

    // Close the server socket
    close(sock_server);

    return 0;
}