//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Print the server's address and port
    printf("Connected to %s port %d\n", inet_ntoa(server.sin_addr), ntohs(server.sin_port));

    // Start the port scanning loop
    for (port = 1; port <= PORT_RANGE; port++) {
        // Set up the client address
        memset(&client, 0, sizeof(client));
        client.sin_family = AF_INET;
        client.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &client.sin_addr);

        // Send a SYN packet to the server
        if (send(sock, "SYN", 3, 0) < 0) {
            perror("Send failed");
            exit(EXIT_FAILURE);
        }

        // Wait for a response
        if (recv(sock, buffer, 256, 0) < 0) {
            perror("Receive failed");
            exit(EXIT_FAILURE);
        }

        // Print the response
        printf("Received response from %s port %d: %s\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port), buffer);
    }

    // Close the socket
    close(sock);

    return 0;
}