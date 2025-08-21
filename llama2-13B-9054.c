//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char message[256];
    char encrypted_message[256];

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

    // Bind the server socket to the address and port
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
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the message from the client
        printf("Client message: ");
        fgets(message, 256, stdin);

        // Encrypt the message using a simple substitution cipher
        for (int i = 0; i < strlen(message); i++) {
            if (message[i] == 'a') {
                encrypted_message[i] = 'b';
            } else if (message[i] == 'b') {
                encrypted_message[i] = 'a';
            } else {
                encrypted_message[i] = message[i];
            }
        }

        // Send the encrypted message back to the client
        send(client_sock, encrypted_message, strlen(encrypted_message), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}