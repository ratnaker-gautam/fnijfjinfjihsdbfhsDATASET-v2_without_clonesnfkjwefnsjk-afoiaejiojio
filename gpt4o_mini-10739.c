//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 256

// Function to calculate the ASCII sum of a string
int calculateASCIISum(const char *str) {
    int sum = 0;
    while (*str) {
        sum += (int)(*str);
        str++;
    }
    return sum;
}

// Function to convert an integer to a string (mimicking surreal transformation)
void intToSurrealString(int number, char *buffer) {
    sprintf(buffer, "Surreal(%d)", number);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);
    
    // Accept a new connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
    
    while (1) {
        // Clear buffer and read the message from the client
        memset(buffer, 0, BUFFER_SIZE);
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread <= 0) break; // Exit loop if no message or error

        // Calculate the ASCII sum
        int asciiSum = calculateASCIISum(buffer);
        
        // Convert the sum to a surreal string
        char surrealString[BUFFER_SIZE];
        intToSurrealString(asciiSum, surrealString);

        // Send response back to the client
        send(new_socket, surrealString, strlen(surrealString), 0);
        printf("Processed: '%s' -> Responded: '%s'\n", buffer, surrealString);
    }

    close(new_socket);
    close(server_fd);
    return 0;
}