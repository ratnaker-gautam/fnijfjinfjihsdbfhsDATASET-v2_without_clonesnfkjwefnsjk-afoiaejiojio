//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/select.h>

#define BUFFER_SIZE 1024

int main() {
    int sock_server, sock_client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create the server socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port number for the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the server socket to the address and port
    if (bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock_server, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        sock_client = accept(sock_server, (struct sockaddr *)&client_addr, &client_len);
        if (sock_client < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Client connected from IP address %s and port %d...\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read and write messages to the client
        while (1) {
            read(sock_client, buffer, BUFFER_SIZE);
            if (buffer[0] == '\0') {
                break;
            }
            send(sock_client, buffer, strlen(buffer), 0);
        }

        // Close the client socket
        close(sock_client);
    }

    return 0;
}