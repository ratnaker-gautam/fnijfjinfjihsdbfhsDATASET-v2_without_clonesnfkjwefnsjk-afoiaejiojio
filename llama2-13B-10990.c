//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

// Structure to hold client information
struct client {
    int sock;   // Socket descriptor
    char name[50]; // Client name
    char IP[20]; // Client IP address
};

// Function to handle client connections
void handle_clients(int sock) {
    struct client client;
    socklen_t len = sizeof(client);
    char buffer[256];

    // Loop until client disconnects
    while (1) {
        // Receive data from client
        recvfrom(sock, buffer, 256, 0, (struct sockaddr *)&client, &len);

        // Print received message
        printf("Received message from client: %s\n", buffer);

        // Handle message based on client's name
        if (strcmp(client.name, "Player1") == 0) {
            // Update player position
            char *pos = strtok(buffer, " ");
            int x = atoi(pos);
            pos = strtok(NULL, " ");
            int y = atoi(pos);
            printf("Player1 position: (%d, %d)\n", x, y);
        } else if (strcmp(client.name, "Player2") == 0) {
            // Update player position
            char *pos = strtok(buffer, " ");
            int x = atoi(pos);
            pos = strtok(NULL, " ");
            int y = atoi(pos);
            printf("Player2 position: (%d, %d)\n", x, y);
        }

        // Send response back to client
        sendto(sock, "Hello, client!", 13, 0, (struct sockaddr *)&client, sizeof(client));
    }
}

// Function to handle server communication
void handle_server(int sock) {
    struct client client;
    socklen_t len = sizeof(client);
    char buffer[256];

    // Loop until server disconnects
    while (1) {
        // Receive data from client
        recvfrom(sock, buffer, 256, 0, (struct sockaddr *)&client, &len);

        // Print received message
        printf("Received message from client: %s\n", buffer);

        // Update game board based on client's position
        if (strcmp(client.name, "Player1") == 0) {
            // Update player position
            char *pos = strtok(buffer, " ");
            int x = atoi(pos);
            pos = strtok(NULL, " ");
            int y = atoi(pos);
            printf("Player1 position: (%d, %d)\n", x, y);
        } else if (strcmp(client.name, "Player2") == 0) {
            // Update player position
            char *pos = strtok(buffer, " ");
            int x = atoi(pos);
            pos = strtok(NULL, " ");
            int y = atoi(pos);
            printf("Player2 position: (%d, %d)\n", x, y);
        }

        // Send response back to client
        sendto(sock, "Hello, client!", 13, 0, (struct sockaddr *)&client, sizeof(client));
    }
}

int main(int argc, char *argv[]) {
    // Create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("Listening failed");
        exit(1);
    }

    // Accept incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

    // Handle client connections
    handle_clients(client_sock);

    // Close socket
    close(client_sock);

    return 0;
}