//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define PORT 8080

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];
    char *message;

    // Create a TCP server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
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

    while (1) {
        // Accept an incoming connection
        if ((cli_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read message from client
        read(cli_sock, buffer, 1024);
        message = buffer;

        // Convert message to uppercase
        for (int i = 0; message[i] != '\0'; i++) {
            message[i] = toupper(message[i]);
        }

        // Send the converted message back to the client
        send(cli_sock, message, strlen(message), 0);

        // Close the socket
        close(cli_sock);
    }

    return 0;
}