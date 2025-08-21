//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

typedef struct {
    char name[50];
    int credits;
} Spaceship;

Spaceship spaceships[MAX_CLIENTS];

void initialize_spaceships() {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        snprintf(spaceships[i].name, sizeof(spaceships[i].name), "Spaceship%d", i + 1);
        spaceships[i].credits = 1000 + (rand() % 1000);
    }
}

void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE];
    int valread;

    valread = read(new_socket, buffer, BUFFER_SIZE);
    buffer[valread] = '\0';

    int spaceship_index = atoi(buffer);
    if (spaceship_index < 0 || spaceship_index >= MAX_CLIENTS) {
        snprintf(buffer, sizeof(buffer), "Invalid spaceship index! Available: 0 to %d\n", MAX_CLIENTS - 1);
        send(new_socket, buffer, strlen(buffer), 0);
    } else {
        snprintf(buffer, sizeof(buffer), "Spaceship Name: %s\nCredits: %d\n", spaceships[spaceship_index].name, spaceships[spaceship_index].credits);
        send(new_socket, buffer, strlen(buffer), 0);
    }
    
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Initialize spaceships
    srand(time(NULL));
    initialize_spaceships();

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Assigning the address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Marking the socket to listen
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("🚀 Space Trading Hub is Ready! Waiting for spaceships to connect...\n");

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        
        printf("🌌 Connected to a spaceship!\n");
        handle_client(new_socket);
    }

    return 0;
}