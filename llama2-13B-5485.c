//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket: ");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(1234)
    };

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket: ");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening for incoming connections: ");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Error accepting incoming connection: ");
        exit(EXIT_FAILURE);
    }

    // Read from the client
    char buffer[MAX_CLIENT_LENGTH];
    int bytes_read = read(client_sock, buffer, MAX_CLIENT_LENGTH);
    if (bytes_read < 0) {
        perror("Error reading from client: ");
        exit(EXIT_FAILURE);
    }

    // Print the message from the client
    printf("Received message from client: %s\n", buffer);

    // Send a response back to the client
    char *response = "Hello, client! How are you today?";
    int bytes_written = write(client_sock, response, strlen(response));
    if (bytes_written < 0) {
        perror("Error writing to client: ");
        exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(client_sock);

    // Print a success message
    printf("Connection established successfully! \n");

    return 0;
}