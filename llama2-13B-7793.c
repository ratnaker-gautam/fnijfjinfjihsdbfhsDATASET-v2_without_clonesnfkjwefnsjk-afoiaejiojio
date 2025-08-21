//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080

struct user {
    char name[50];
    char message[100];
};

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(server_fd, (struct sockaddr*) &server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr*) &client, &client_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read message from client
        read(client_fd, buffer, 255);
        printf("Client message: %s\n", buffer);

        // Generate a random response
        srand(time(NULL));
        int random_num = rand() % 100;
        if (random_num < 50) {
            strcpy(buffer, "Oh no, a pirate just stole your treasure!");
        } else if (random_num < 75) {
            strcpy(buffer, "A dragon just flew by and breathed a stream of fire!");
        } else {
            strcpy(buffer, "A giant spaghetti monster just appeared and started juggling lemons!");
        }

        // Send response back to client
        send(client_fd, buffer, strlen(buffer), 0);

        // Close the client socket
        close(client_fd);
    }

    return 0;
}