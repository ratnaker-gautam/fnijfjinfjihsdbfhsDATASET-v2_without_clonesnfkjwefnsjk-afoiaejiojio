//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

struct client {
    int sock;
    char name[50];
};

int main(void) {
    int listen_sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[BUFFER_SIZE];
    int num_clients = 0;

    // Create the listening socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the listening socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        client_sock = accept(listen_sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Add the client to the list of connected clients
        num_clients++;
        printf("Client connected: %s\n", inet_ntoa(client.sin_addr));

        // Loop until the client disconnects
        while (1) {
            // Read data from the client
            read(client_sock, buffer, BUFFER_SIZE);

            // Print the received message
            printf("Received message from client: %s\n", buffer);

            // Send a response back to the client
            char *message = "Hello, client!";
            send(client_sock, message, strlen(message), 0);

            // Check if the client has disconnected
            if (num_clients == 0)
                break;
        }

        // Close the client socket
        close(client_sock);
    }

    // Close the listening socket
    close(listen_sock);

    return 0;
}