//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

float celsius_to_fahrenheit(float celsius) {
    return (celsius * 9/5) + 32;
}

float fahrenheit_to_celsius(float fahrenheit) {
    return (fahrenheit - 32) * 5/9;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Temperature conversion server running on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read client request
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received request: %s\n", buffer);

        // Process conversion
        char type;
        float value;
        sscanf(buffer, "%f %c", &value, &type);

        float result;
        if (type == 'C' || type == 'c') {
            result = celsius_to_fahrenheit(value);
            snprintf(buffer, BUFFER_SIZE, "%.2f F", result);
        } else if (type == 'F' || type == 'f') {
            result = fahrenheit_to_celsius(value);
            snprintf(buffer, BUFFER_SIZE, "%.2f C", result);
        } else {
            snprintf(buffer, BUFFER_SIZE, "Invalid request");
        }

        // Send the result back to the client
        send(new_socket, buffer, strlen(buffer), 0);
        close(new_socket);
    }

    return 0;
}