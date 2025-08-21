//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: multiplayer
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
    int bytes_recv, bytes_sent;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read data from the client
        bytes_recv = read(client_sock, buffer, 256);
        if (bytes_recv < 0) {
            perror("read failed");
            close(client_sock);
            continue;
        }

        // Print the received data
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        bytes_sent = send(client_sock, "Hello, client!", 13, 0);
        if (bytes_sent < 0) {
            perror("send failed");
            close(client_sock);
            continue;
        }

        printf("Message sent to client: %d bytes\n", bytes_sent);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}