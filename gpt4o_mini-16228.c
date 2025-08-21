//GPT-4o-mini DATASET v1.0 Category: Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    int guess;
    int number_to_guess = rand() % 100 + 1; // Generate number between 1 and 100
    printf("Generated number for this session: %d\n", number_to_guess);
    
    while (1) {
        // Receive guess from client
        recv(client_socket, &guess, sizeof(guess), 0);
        
        if (guess < number_to_guess) {
            char *response = "Too low!";
            send(client_socket, response, strlen(response), 0);
        } else if (guess > number_to_guess) {
            char *response = "Too high!";
            send(client_socket, response, strlen(response), 0);
        } else {
            char *response = "Correct!";
            send(client_socket, response, strlen(response), 0);
            break; // Exit loop when correct guess
        }
    }
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    srand(time(NULL)); // Seed for random number generation
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Waiting for clients...\n");

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Client accept failed");
            continue;
        }
        printf("Client connected!\n");
        handle_client(client_socket); // handle each client in a single thread
    }

    close(server_socket);
    return 0;
}