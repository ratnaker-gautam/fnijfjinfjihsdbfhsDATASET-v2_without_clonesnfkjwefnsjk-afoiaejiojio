//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int num_clients = 0;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        new_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (new_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Increment the number of clients
        num_clients++;

        // Loop through the clients and handle their messages
        for (int i = 0; i < num_clients; i++) {
            if (recv(new_sock, buffer, BUFFER_SIZE, 0) > 0) {
                // Print the message from the client
                printf("Client %d: %s\n", i, buffer);

                // Send the message to all other clients
                for (int j = i + 1; j < num_clients; j++) {
                    if (send(j == i ? new_sock : sock, buffer, BUFFER_SIZE, 0) < 0) {
                        perror("Sending message failed");
                    }
                }
            }
        }
    }

    return 0;
}