//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

void tell_a_joke(int client_socket) {
    const char *jokes[] = {
        "Why do cows have hooves instead of feet? Because they lactose!",
        "What do you get when you cross a snowman and a vampire? Frostbite!",
        "Why was the math book sad? Because it had too many problems!",
        "I would tell you a joke about an elevator, but it's an uplifting experience!",
        "Why don't skeletons fight each other? They don't have the guts!",
        "I told my wife she was drawing her eyebrows too high. She looked surprised!"
    };

    int random_index = rand() % (sizeof(jokes)/sizeof(jokes[0]));
    char *joke = jokes[random_index];

    send(client_socket, joke, strlen(joke), 0);
    printf("Sent a joke to client: %s\n", joke);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t addr_size;
    char buffer[BUF_SIZE];

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }
    
    // Prepare the sockaddr_in structure
    server_address.sin_family = AF_INET; // IPv4
    server_address.sin_addr.s_addr = INADDR_ANY; // localhost
    server_address.sin_port = htons(PORT); // Convert to big-endian

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Bingo! Server is ready to receive jokes 🎉 on port %d\n", PORT);

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Main loop to accept clients
    while (1) {
        printf("Waiting for a client's laughter...\n");
        addr_size = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr*)&client_address, &addr_size);
        
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Keep waiting for other clients
        }

        // Announce the unexpected joy of having a new client
        printf("A new friend has joined the joke party! 🎈\n");

        // Send a joke to the client
        tell_a_joke(client_socket);

        // Close client socket after the joke is told
        close(client_socket);
        printf("Client has left the party. Time for another joke!\n");
    }

    // Close the server socket (never reached in this loop, but for completeness)
    close(server_socket);
    return 0;
}