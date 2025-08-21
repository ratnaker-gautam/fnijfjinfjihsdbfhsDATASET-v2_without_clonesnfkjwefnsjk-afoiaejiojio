//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function Prototypes
void error(const char *msg);
void reverseString(char *str);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];

    // Step 1: Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket");
    }
    printf("Socket created successfully!\n");

    // Step 2: Initialize server address structure
    memset(&server_addr, 0, sizeof(server_addr)); // Clear structure
    server_addr.sin_family = AF_INET;             // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY;    // Any IP address
    server_addr.sin_port = htons(PORT);            // Convert to network byte order

    // Step 3: Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Binding failed");
    }
    printf("Binding done on port %d\n", PORT);

    // Step 4: Listen for incoming connections
    listen(server_socket, 5);
    printf("Listening for connections...\n");

    client_len = sizeof(client_addr);

    // Step 5: Accept a connection from a client
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
    if (client_socket < 0) {
        error("Accept failed");
    }
    printf("Connection established with client.\n");

    // Step 6: Receive a message from the client
    memset(buffer, 0, BUFFER_SIZE);
    int n = read(client_socket, buffer, BUFFER_SIZE);
    if (n <= 0) {
        error("Read error");
    }
    printf("Received message: %s\n", buffer);

    // Step 7: Reverse the received message
    reverseString(buffer);
    printf("Reversed message: %s\n", buffer);

    // Step 8: Send the reversed message back to the client
    n = write(client_socket, buffer, strlen(buffer));
    if (n < 0) {
        error("Write error");
    }
    printf("Reversed message sent to client.\n");

    // Step 9: Close the sockets
    close(client_socket);
    close(server_socket);
    printf("Sockets closed successfully.\n");

    return 0;
}

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Error handling function
void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}