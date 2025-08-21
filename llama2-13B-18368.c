//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/select.h>

#define MAX_CLIENT_CONNECTIONS 100
#define MAX_MESSAGE_LENGTH 1024

struct client_connection {
    int sock;
    char ip[INET_ADDRSTRLEN];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    // Accept incoming connections
    struct client_connection *client_conn = NULL;
    while (1) {
        client_conn = malloc(sizeof(struct client_connection));
        if (client_conn == NULL) {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }

        // Accept the incoming connection
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            free(client_conn);
            continue;
        }

        // Get the client IP address and port
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);

        // Print the client IP address and port
        printf("Client connected from IP address %s and port %d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle incoming messages from the client
        while (1) {
            char buffer[MAX_MESSAGE_LENGTH];
            int bytes_read = read(client_sock, buffer, MAX_MESSAGE_LENGTH);
            if (bytes_read < 0) {
                perror("read failed");
                break;
            }

            // Print the incoming message
            printf("Received message from client: %s\n", buffer);

            // Send a response back to the client
            char *message = "Hello, client!";
            int bytes_written = write(client_sock, message, strlen(message));
            if (bytes_written < 0) {
                perror("write failed");
                break;
            }
        }

        // Close the client socket
        close(client_sock);

        // Free the client connection structure
        free(client_conn);
    }

    return 0;
}