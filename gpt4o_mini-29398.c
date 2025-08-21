//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void playGame(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    const char *options[] = {"Rock", "Paper", "Scissors"};
    const char *results[] = {"Draw", "Client Wins", "Server Wins"};
    
    while(1) {
        int client_choice = -1;
        printf("Server is waiting for client's choice...\n");

        // Receive choice from client
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread <= 0) {
            printf("Connection closed or error occurred\n");
            break;
        }

        // Convert received message to integer choice
        client_choice = atoi(buffer);
        if (client_choice < 0 || client_choice > 2) {
            printf("Invalid choice from client, closing connection.\n");
            break;
        }
        
        // Server's random choice
        int server_choice = rand() % 3;
        printf("Client chose: %s, Server chose: %s\n", options[client_choice], options[server_choice]);

        // Determine winner
        int winner = (3 + client_choice - server_choice) % 3; // 0 -> Draw, 1 -> Client Wins, 2 -> Server Wins

        // Send back result
        snprintf(buffer, BUFFER_SIZE, "%s", results[winner]);
        send(new_socket, buffer, strlen(buffer), 0);
        printf("Result sent to client: %s\n", buffer);
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Define the type of socket created
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Bind to any address
    address.sin_port = htons(PORT); // Port number

    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a connection from a client
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected\n");
        playGame(new_socket);
        close(new_socket);
        printf("Client disconnected\n");
    }

    close(server_fd);
    return 0;
}