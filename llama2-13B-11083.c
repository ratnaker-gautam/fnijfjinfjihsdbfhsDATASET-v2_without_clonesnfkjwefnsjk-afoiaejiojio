//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, cli_sock;
    struct sockaddr_in server, client;
    socklen_t clilen;
    char buffer[256];
    int rv;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    clilen = sizeof(client);
    cli_sock = accept(sock, (struct sockaddr *)&client, &clilen);
    if (cli_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client IP address %s and port %d...\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Read data from the client
    read(cli_sock, buffer, 256);
    printf("Client message: %s\n", buffer);

    // Handle the error gracefully
    if (buffer[0] == 'E') {
        printf("Error message received from client. Shutting down server...\n");
        close(sock);
        close(cli_sock);
        exit(EXIT_FAILURE);
    }

    // Send a response back to the client
    char *message = "Hello, client!";
    send(cli_sock, message, strlen(message), 0);

    // Close the client socket
    close(cli_sock);

    // Shut down the server socket
    close(sock);

    return 0;
}