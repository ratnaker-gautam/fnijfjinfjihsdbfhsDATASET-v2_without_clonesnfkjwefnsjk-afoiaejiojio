//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];
    int rval;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding server socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Error accepting incoming connection");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted from client %s...\n", inet_ntoa(client.sin_addr));

        // Read data from the client
        rval = read(client_sock, buffer, 256);
        if (rval < 0) {
            perror("Error reading data from client");
            exit(EXIT_FAILURE);
        }

        // Handle the client data
        if (strstr(buffer, "HELLO")) {
            printf("Received HELLO from client %s...\n", inet_ntoa(client.sin_addr));
        } else if (strstr(buffer, "GOODBYE")) {
            printf("Received GOODBYE from client %s...\n", inet_ntoa(client.sin_addr));
        } else {
            printf("Received unknown message from client %s...\n", inet_ntoa(client.sin_addr));
        }

        // Send a response back to the client
        char *message = "Hello, client!";
        rval = send(client_sock, message, strlen(message), 0);
        if (rval < 0) {
            perror("Error sending response to client");
            exit(EXIT_FAILURE);
        }

        // Close the client socket
        close(client_sock);
    }

    return 0;
}