//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_command(const char *command, int *light_status) {
    if (strcmp(command, "ON") == 0) {
        *light_status = 1;
        printf("Light is turned ON.\n");
    } else if (strcmp(command, "OFF") == 0) {
        *light_status = 0;
        printf("Light is turned OFF.\n");
    } else {
        printf("Invalid command. Use 'ON' or 'OFF'.\n");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    int light_status = 0; // 0 = OFF, 1 = ON

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Smart Home Server is running. Waiting for commands...\n");

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accepting connection failed");
            continue;
        }

        // Read command from the client
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received command: %s\n", buffer);
        
        // Handle the command
        handle_command(buffer, &light_status);

        // Send response back to the client
        const char *response = light_status ? "Light is ON" : "Light is OFF";
        send(new_socket, response, strlen(response), 0);
        
        memset(buffer, 0, sizeof(buffer)); // Clear the buffer
        close(new_socket); // Close the socket for this connection
    }

    close(server_fd); // Close the server socket (unreachable in this loop)
    return 0;
}