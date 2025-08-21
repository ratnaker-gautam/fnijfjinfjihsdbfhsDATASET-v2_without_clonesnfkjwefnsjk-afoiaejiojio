//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void convert_temperature(char *input, char *output) {
    char type;
    float value, result;
    sscanf(input, "%f %c", &value, &type);

    if (type == 'C' || type == 'c') {
        result = (value * 9.0 / 5.0) + 32.0; // Celsius to Fahrenheit
        sprintf(output, "%.2f F", result);
    } else if (type == 'F' || type == 'f') {
        result = (value - 32.0) * 5.0 / 9.0; // Fahrenheit to Celsius
        sprintf(output, "%.2f C", result);
    } else {
        strcpy(output, "Invalid temperature type. Use 'C' or 'F'.");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE];

    // Create socket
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

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        // Read the incoming message
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received: %s\n", buffer);

        // Process temperature conversion
        convert_temperature(buffer, response);

        // Send response back to the client
        send(new_socket, response, strlen(response), 0);
        close(new_socket);
    }

    return 0;
}