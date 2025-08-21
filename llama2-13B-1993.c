//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8888

int main(int argc, char *argv[]) {
    int sock1, sock2;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create server socket
    if ((sock1 = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind server socket
    if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock1, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept incoming connection
    if ((sock2 = accept(sock1, (struct sockaddr *)&client, &client_len)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client...\n");

    // Game loop
    while (1) {
        // Receive data from client
        recv(sock2, buffer, 256, 0);

        // Process received data
        printf("Received message from client: %s\n", buffer);

        // Send response to client
        char *message = "Hello, client!";
        send(sock2, message, strlen(message), 0);

        // Sleep for 1 second to avoid overloading the network
        sleep(1);
    }

    // Close sockets
    close(sock1);
    close(sock2);

    return 0;
}