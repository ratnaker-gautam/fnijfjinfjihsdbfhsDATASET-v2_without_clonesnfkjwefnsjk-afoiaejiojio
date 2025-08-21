//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define PORT_RANGE 1024 - 65535

struct client_info {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[100];
};

int main(int argc, char *argv[]) {
    int sock_fd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int max_clients = 0;
    struct client_info clients[MAX_CLIENT_CONNECTIONS];

    // Create the server socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address and listen for incoming connections
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock_fd, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections and handle client requests
    while (1) {
        // Accept a new client connection
        client_sock = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Create a new client_info struct to store client information
        struct client_info *client = &clients[max_clients];
        client->sock = client_sock;
        client->client_addr = client_addr;

        // Print client information
        printf("New client connection from IP: %s, Port: %d\n",
               inet_ntoa(client->client_addr.sin_addr),
               ntohs(client->client_addr.sin_port));

        // Handle client requests
        while (1) {
            // Read client request
            char buffer[1024];
            read(client->sock, buffer, 1024);

            // Process client request
            if (strcmp(buffer, "QUIT") == 0) {
                break;
            }

            // Send response back to client
            char *response = "Hello, client!";
            send(client->sock, response, strlen(response), 0);
        }

        // Close client socket and free memory
        close(client->sock);
        free(client);

        // Update maximum number of clients
        max_clients++;
    }

    // Close server socket
    close(sock_fd);

    return 0;
}