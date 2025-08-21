//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complex
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

struct host_info {
    int port;
    char host[MAX_HOST_LEN];
};

int main() {
    int sock, cli_sock;
    struct sockaddr_in server, client;
    struct host_info targets[10];
    int i, j, k;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("Listening failed");
        exit(1);
    }

    // Loop to accept connections
    for (i = 0; i < 10; i++) {
        // Create a new socket for the client
        cli_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (cli_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Get the client's address and port
        getpeername(cli_sock, (struct sockaddr *)&client, &client_len);
        sprintf(targets[i].host, "%s", inet_ntoa(client.sin_addr));
        targets[i].port = ntohs(client.sin_port);

        // Print the client information
        printf("Client %d: %s (%d)\n", i, targets[i].host, targets[i].port);

        // Close the client socket
        close(cli_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}