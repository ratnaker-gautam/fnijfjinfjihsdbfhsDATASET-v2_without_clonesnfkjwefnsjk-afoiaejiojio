//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Function to handle the client connection
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Communication loop with the client
    while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the string
        printf("Client: %s\n", buffer);

        // Respond to client
        if (strcmp(buffer, "exit\n") == 0) {
            write(client_socket, "Goodbye!\n", 9);
            break;
        } else {
            char response[BUFFER_SIZE];
            snprintf(response, sizeof(response), "Message received: %s", buffer);
            write(client_socket, response, strlen(response));
        }
    }

    close(client_socket);
}

// Recursive function to accept clients
void accept_clients(int server_socket, int count) {
    if (count < MAX_CLIENTS) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);

        if (client_socket < 0) {
            perror("Accept failed");
            return;
        }

        printf("Accepted connection from a client\n");
        handle_client(client_socket);
        accept_clients(server_socket, count + 1); // Recur to handle next client
    }
}

int main() {
    int server_socket;
    struct sockaddr_in server_addr;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on any interface
    server_addr.sin_port = htons(PORT); // Convert port to network byte order

    // Binding the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);
    
    // Accept clients recursively
    accept_clients(server_socket, 0);

    close(server_socket);
    return 0;
}