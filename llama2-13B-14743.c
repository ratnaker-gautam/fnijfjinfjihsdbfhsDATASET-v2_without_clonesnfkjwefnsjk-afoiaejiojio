//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

struct user {
    char name[50];
    char kingdom[50];
};

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, cli_server;
    socklen_t cli_len = sizeof(cli_server);
    char buffer[BUFFER_SIZE];
    struct user client;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        cli_sock = accept(sock, (struct sockaddr*)&cli_server, &cli_len);
        if (cli_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Read the client's name and kingdom
        read(cli_sock, buffer, BUFFER_SIZE);
        sscanf(buffer, "%s %s", client.name, client.kingdom);

        // Print the client's name and kingdom
        printf("Client connected: %s, %s\n", client.name, client.kingdom);

        // Echo the client's message back to them
        send(cli_sock, buffer, strlen(buffer), 0);

        // Close the client socket
        close(cli_sock);
    }

    return 0;
}