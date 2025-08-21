//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: dynamic
// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    int random_number, guess;

    srand(time(NULL));
    random_number = rand() % 100 + 1; // Generate random number between 1 and 100

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for client to connect...\n");
    
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Client acceptance failed");
        exit(EXIT_FAILURE);
    }

    printf("Client connected.\n");

    while (1) {
        read(new_socket, buffer, BUFFER_SIZE);
        guess = atoi(buffer);
        if (guess < random_number) {
            send(new_socket, "high", strlen("high"), 0);
        } else if (guess > random_number) {
            send(new_socket, "low", strlen("low"), 0);
        } else {
            send(new_socket, "correct", strlen("correct"), 0);
            printf("Client guessed the number!\n");
            break;
        }
        memset(buffer, 0, sizeof(buffer));
    }

    close(new_socket);
    close(server_fd);
    return 0;
}