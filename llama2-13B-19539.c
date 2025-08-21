//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Read the client's request
        read(client_sock, buffer, BUFFER_SIZE);
        printf("Client request: %s\n", buffer);

        // Convert the client's request to uppercase
        char *uppercase_buffer = malloc(strlen(buffer) + 1);
        for (int i = 0; i < strlen(buffer); i++) {
            uppercase_buffer[i] = toupper(buffer[i]);
        }
        uppercase_buffer[strlen(buffer)] = '\0';

        // Send the converted request back to the client
        send(client_sock, uppercase_buffer, strlen(uppercase_buffer), 0);

        // Free the memory allocated for the uppercase buffer
        free(uppercase_buffer);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}