//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: excited
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 256

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Seed random number generator
    srand(time(NULL));
    int number_to_guess = rand() % 100 + 1; // Number between 1 and 100
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server ready. Guess the number between 1 and 100!\n");

    // Accept a connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Game loop
    while (1) {
        int client_guess;
        recv(new_socket, &client_guess, sizeof(client_guess), 0);
        printf("Client guessed: %d\n", client_guess);

        if (client_guess > number_to_guess) {
            send(new_socket, "Too high!", strlen("Too high!"), 0);
        } else if (client_guess < number_to_guess) {
            send(new_socket, "Too low!", strlen("Too low!"), 0);
        } else {
            send(new_socket, "Correct! You've guessed the number!", strlen("Correct! You've guessed the number!"), 0);
            break;
        }
    }

    // Cleanup
    close(new_socket);
    close(server_fd);
    return 0;
}