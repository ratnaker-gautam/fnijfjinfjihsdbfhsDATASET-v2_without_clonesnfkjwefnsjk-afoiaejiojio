//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define PORT 8080

struct client_info {
    int sock;
    char IP[16];
};

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the listening socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("Error creating listen socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the listening socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding listen socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1) {
        // Create a new socket for the client
        client_sock = accept(listen_sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("Error accepting incoming connection");
            exit(EXIT_FAILURE);
        }

        // Print the client IP address and port
        printf("Client IP: %s, Port: %d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Read data from the client
        read(client_sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_sock, message, strlen(message), 0);

        // Close the client socket
        close(client_sock);
    }

    // Close the listening socket
    close(listen_sock);

    return 0;
}