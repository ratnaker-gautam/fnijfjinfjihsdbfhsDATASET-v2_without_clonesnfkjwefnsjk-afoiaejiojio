//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct user {
    char name[50];
    char message[100];
};

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, cli_server;
    socklen_t cli_len = sizeof(cli_server);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        cli_sock = accept(sock, (struct sockaddr *)&cli_server, &cli_len);
        if (cli_sock < 0) {
            perror("accept failed");
            continue;
        }

        // Read the client's message
        read(cli_sock, buffer, 255);
        printf("Client message: %s\n", buffer);

        // Process the client's message
        if (strcmp(buffer, "hello") == 0) {
            printf("Hello, client!\n");
            send(cli_sock, "Hello, server!\n", 13, 0);
        } else if (strcmp(buffer, "goodbye") == 0) {
            printf("Goodbye, client!\n");
            close(cli_sock);
        } else {
            printf("Invalid message from client...\n");
        }
    }

    close(sock);
    return 0;
}