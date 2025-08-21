//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Welcome message
    char *welcome_msg = "Greetings, Earthling! You've connected to the Infinite Banana Server!\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    // Keep communicating with client
    while ((read_size = recv(client_socket, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate the string
        
        // If the client is curious
        if (strcmp(buffer, "What's the secret of life?\n") == 0) {
            char *response = "The secret of life is... 42! ✨\n";
            send(client_socket, response, strlen(response), 0);
        } else if (strcmp(buffer, "Tell me a joke!\n") == 0) {
            char *joke = "Why do programmers prefer dark mode? Because light attracts bugs! 🐛\n";
            send(client_socket, joke, strlen(joke), 0);
        } else if (strncmp(buffer, "exit", 4) == 0) {
            char *farewell_msg = "You have been banished from the Infinite Banana Server! 🍌👋\n";
            send(client_socket, farewell_msg, strlen(farewell_msg), 0);
            break;
        } else {
            char *default_response = "Hmm... I'm not programmed for that! Ask me for a joke or the secret of life.\n";
            send(client_socket, default_response, strlen(default_response), 0);
        }
    }
    
    if (read_size == 0) {
        printf("Client disconnected.\n");
    } else if (read_size == -1) {
        perror("recv failed");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed!");
        return EXIT_FAILURE;
    }
    
    // Setting up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed!");
        close(server_socket);
        return EXIT_FAILURE;
    }
    
    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Failed to listen!");
        close(server_socket);
        return EXIT_FAILURE;
    }
    
    printf("Infinite Banana Server is running on port %d. 🍌🎉\n", PORT);
    printf("Feel free to connect with a client and ask about the meaning of life!\n");

    while (1) {
        addr_size = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Client acceptance failed!");
            continue;
        }
        
        printf("Client connected! 🚀\n");
        
        // Create a new process for each client
        if (fork() == 0) {
            close(server_socket);  // Child process doesn't need the listening socket
            handle_client(client_socket);
            exit(0);
        }
        
        close(client_socket); // Parent process doesn't need the connected socket
    }
    
    // Clean up server socket (not reachable, but just in case)
    close(server_socket);
    
    return EXIT_SUCCESS;
}