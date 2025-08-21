//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send welcome message to the client
    const char *welcome = "Welcome to the artistic C Firewall!\n";
    send(client_socket, welcome, strlen(welcome), 0);

    // Listening for messages from the client
    while ((bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_read] = '\0';  // Null-terminate the received string
        printf("Received: %s", buffer);

        // Firewall logic: simple keyword filtering (artistic style)
        if (strstr(buffer, "ban") != NULL) {
            const char *blocked_msg = "You can't use banned words here!\n";
            send(client_socket, blocked_msg, strlen(blocked_msg), 0);
            printf("Blocked a message containing 'ban'.\n");
        } else {
            // Echoing back the received message with a twist
            char response[BUFFER_SIZE];
            snprintf(response, sizeof(response), "Echo: %s", buffer);
            send(client_socket, response, strlen(response), 0);
        }
    }

    if (bytes_read == -1) {
        perror("recv failed");
    }

    // Close the socket when done
    close(client_socket);
    printf("Client disconnected.\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully.\n");

    // Set server address parameters
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Socket bound to port %d.\n", PORT);

    // Listening for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Listening for incoming connections...\n");

    while (1) {
        // Accepting a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }
        printf("New client connected.\n");

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}