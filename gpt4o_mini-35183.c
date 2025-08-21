//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void serveClient(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Serve the client with some networking lolz
    printf("🎉 New client connected! 🎉\n");

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer)-1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate buffer
        printf("Client says: %s\n", buffer);

        // Add some network fun (and puns) before sending back
        if (strstr(buffer, "ping") != NULL) {
            char *echo = "Pong! 🌊";
            send(client_socket, echo, strlen(echo), 0);
        } else if (strstr(buffer, "hello") != NULL) {
            char *greeting = "Well hello there! 🎩";
            send(client_socket, greeting, strlen(greeting), 0);
        } else if (strstr(buffer, "bye") != NULL) {
            char *farewell = "Don't go! We were having fun! 😢";
            send(client_socket, farewell, strlen(farewell), 0);
            break;
        } else {
            char *unknown = "I am not sure what that means. Are you speaking human? 🤔";
            send(client_socket, unknown, strlen(unknown), 0);
        }
    }

    if (bytes_read == 0) {
        printf("Client disconnected. Time to grab a snack! 🍿\n");
    } else {
        perror("Read error");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET; // Use IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on any interface
    server_addr.sin_port = htons(PORT); // Assign the port

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is up and running on port %d! Waiting for a client to tickle my funny bone... 😄\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        
        if (client_socket < 0) {
            perror("Could not accept client");
            continue; // Try again for the next client
        }

        serveClient(client_socket);
    }

    close(server_socket);
    return 0;
}