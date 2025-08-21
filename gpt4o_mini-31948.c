//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NUM_TESTS 10

void *handle_client(void *client_socket);
double calculate_speed(size_t data_size, double time_taken);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    pthread_t thread_id;

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Server started. Listening on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Create a thread for the connected client
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
        pthread_detach(thread_id); // Immediately detach the thread
    }

    return 0;
}

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    memset(buffer, 'A', BUFFER_SIZE); // Fill buffer with data
    size_t total_bytes = BUFFER_SIZE * NUM_TESTS;

    printf("Client connected. Starting speed test...\n");

    // Timing the transfer
    clock_t start_time = clock();

    // Simulate sending data to the server
    for (int i = 0; i < NUM_TESTS; i++) {
        send(sock, buffer, BUFFER_SIZE, 0);
    }

    // Calculate total time taken
    double time_taken = (double)(clock() - start_time) / CLOCKS_PER_SEC;
    double speed_mbps = calculate_speed(total_bytes, time_taken);
    
    // Report speed
    printf("Client speed: %.2f Mbps\n", speed_mbps);

    // Close the socket and exit the thread
    close(sock);
    return NULL;
}

double calculate_speed(size_t data_size, double time_taken) {
    // Calculate speed in megabits per second
    return (data_size * 8) / (1024 * 1024 * time_taken);
}