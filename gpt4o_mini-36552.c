//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Function to generate random weather data
void generate_weather_data(char *buffer) {
    srand(time(NULL));
    int temperature = rand() % 41; // Random temperature between 0 to 40
    int humidity = rand() % 101; // Random humidity between 0 to 100

    sprintf(buffer, "Temperature: %d°C, Humidity: %d%%", temperature, humidity);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Weather Station Server is up and running on port %d...\n", PORT);

    // Accept and handle incoming client connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));
        
        generate_weather_data(buffer);
        send(new_socket, buffer, strlen(buffer), 0);
        printf("Sent data to client: %s\n", buffer);
        
        close(new_socket);
        printf("Client disconnected.\n");
    }

    close(server_fd);
    return 0;
}