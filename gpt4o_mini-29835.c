//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    int guess;
    int random_number = rand() % 100 + 1; // Random number between 1 and 100
    printf("Random number generated: %d\n", random_number);

    while (1) {
        recv(client_socket, &guess, sizeof(guess), 0);
        printf("Client guessed: %d\n", guess);

        if (guess < random_number) {
            send(client_socket, "Too low! Try again.", BUFFER_SIZE, 0);
        } else if (guess > random_number) {
            send(client_socket, "Too high! Try again.", BUFFER_SIZE, 0);
        } else {
            send(client_socket, "Congratulations! You guessed it!", BUFFER_SIZE, 0);
            break;
        }
    }
    close(client_socket);
}

int main() {
    srand(time(0)); // Seed random number generator

    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for clients to connect...\n");

    while ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
        printf("Client connected.\n");
        if (fork() == 0) { // Create a new process for each client
            close(server_fd); // Child doesn't need the server socket
            handle_client(client_socket);
            exit(0);
        }
        close(client_socket); // Parent closes client socket
    }

    return 0;
}