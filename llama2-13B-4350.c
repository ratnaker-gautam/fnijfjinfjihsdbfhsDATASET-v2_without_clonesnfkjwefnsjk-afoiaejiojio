//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <err.h>

#define BUFFER_SIZE 1024
#define PORT 8080

struct user {
    char name[50];
    char message[1024];
};

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, cli_server;
    socklen_t cli_len = sizeof(cli_server);
    char buffer[BUFFER_SIZE];
    struct user client;

    // Create the server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    if ((cli_sock = accept(sock, (struct sockaddr *)&cli_server, &cli_len)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client IP address %s port %d\n",
           inet_ntoa(cli_server.sin_addr), ntohs(cli_server.sin_port));

    // Read and write messages
    while (1) {
        read(cli_sock, buffer, BUFFER_SIZE);
        client.message[0] = '\0';
        strncat(client.message, buffer, strlen(buffer));
        client.message[strcspn(client.message, "\n")] = '\0';

        // Send the message back to the client
        send(cli_sock, client.message, strlen(client.message), 0);

        // Receive the next message from the client
        read(cli_sock, buffer, BUFFER_SIZE);
    }

    return 0;
}