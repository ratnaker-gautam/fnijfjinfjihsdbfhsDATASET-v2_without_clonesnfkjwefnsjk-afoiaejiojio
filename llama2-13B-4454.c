//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

struct client_info {
    char client_ip[INET_ADDRSTRLEN];
    char client_port[6];
};

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port for the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Get the client IP and port
        getpeername(client_fd, (struct sockaddr *)&client, &client_len);
        printf("Client connected from IP: %s, port: %s\n",
               inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Read data from the client
        read(client_fd, buffer, 1024);
        printf("Client message: %s\n", buffer);

        // Check if the client message is "SHUTDOWN"
        if (strcmp(buffer, "SHUTDOWN") == 0) {
            printf("Client requested SHUTDOWN\n");
            break;
        }

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_fd, message, strlen(message), 0);

        // Close the client socket
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}