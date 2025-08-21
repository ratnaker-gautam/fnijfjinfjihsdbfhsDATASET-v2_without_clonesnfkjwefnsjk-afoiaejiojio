//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = 0;
    struct sockaddr_in server;
    socklen_t client_len = sizeof(server);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT_RANGE);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Loop indefinitely to handle incoming connections
    while (1) {
        // Accept an incoming connection
        if ((client_len = accept(sock, (struct sockaddr *)&server, NULL)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read data from the client
        read(client_len, buffer, 256);

        // Print the received data
        printf("Received data: %s\n", buffer);

        // Send a response back to the client
        char *response = "Hello, this is a port scanner!";
        send(client_len, response, strlen(response), 0);

        // Close the socket
        close(client_len);
    }

    // Close the listening socket
    close(sock);

    return 0;
}