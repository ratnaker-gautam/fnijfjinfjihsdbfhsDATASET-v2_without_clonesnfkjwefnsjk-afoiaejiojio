//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <unistd.h>

#define PORT 8080

// Declare the client and server sockets
int client_socket, server_socket;

// Handle SIGINT signal (Ctrl+C) to cleanup resources
void sigint_handler(int signum) {
    printf("Caught SIGINT, exiting...\n");
    close(client_socket);
    close(server_socket);
    exit(0);
}

int main() {
    // Install the SIGINT handler
    signal(SIGINT, sigint_handler);

    // Create a UDP socket for the server
    server_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        return -1;
    }

    // Construct the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        close(server_socket);
        return -1;
    }

    // Create a UDP socket for the client
    client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_socket < 0) {
        perror("Error creating client socket");
        close(server_socket);
        return -1;
    }

    // Construct the client address
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    client_addr.sin_port = htons(PORT);

    // Send a message from the client to the server
    char* message = "Hello from the client!";
    if (sendto(client_socket, message, strlen(message), 0, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("Error sending message from client");
        close(client_socket);
        close(server_socket);
        return -1;
    }

    // Receive a message from the server
    char buffer[1024];
    socklen_t client_addr_len = sizeof(client_addr);
    if (recvfrom(server_socket, buffer, sizeof(buffer), 0, (struct sockaddr *)&client_addr, &client_addr_len) < 0) {
        perror("Error receiving message from server");
        close(client_socket);
        close(server_socket);
        return -1;
    }

    // Print the received message
    printf("Message received from server: %s\n", buffer);

    // Close the client and server sockets
    close(client_socket);
    close(server_socket);

    return 0;
}