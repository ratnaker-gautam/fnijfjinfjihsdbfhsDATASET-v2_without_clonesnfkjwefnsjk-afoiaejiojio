//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        cli_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (cli_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Read the password from the client
        read(cli_sock, buffer, 255);
        printf("Client sent password: %s\n", buffer);

        // Validate the password
        if (strcmp(buffer, "secretsafe") != 0) {
            printf("Invalid password. Connection closed.\n");
            close(cli_sock);
            continue;
        }

        // Create a new password for the client
        char *new_password = "password_generated_by_server";
        printf("New password for client: %s\n", new_password);

        // Send the new password to the client
        send(cli_sock, new_password, strlen(new_password), 0);

        // Close the connection
        close(cli_sock);
    }

    return 0;
}