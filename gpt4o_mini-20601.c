//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 10

const char *jokes[] = {
    "Why did the scarecrow win an award? Because he was outstanding in his field!",
    "I'm on a whiskey diet. I've lost three days already!",
    "Why don’t scientists trust atoms? Because they make up everything!",
    "What do you call fake spaghetti? An impasta!",
    "Why did the bicycle fall over? Because it was two-tired!"
};

void serve_joke(int client_socket) {
    // Choose a random joke
    int joke_index = rand() % (sizeof(jokes) / sizeof(jokes[0]));
    
    // Send the joke to the client
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "Joke for you: %s\n", jokes[joke_index]);
    send(client_socket, buffer, strlen(buffer), 0);
    printf("Sent joke: %s\n", jokes[joke_index]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);

    // Creating Socket File Descriptor
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure the server address structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT); // Port number

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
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

    printf("Joke Server is running on port %d...\n", PORT);

    while (1) {
        // Accept a new client
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Client accept failed");
            continue; // Go back to accept new connections
        }

        // Serve a joke
        serve_joke(client_socket);

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket (this line will not be reached in this loop)
    close(server_socket);
    return 0;
}