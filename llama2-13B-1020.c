//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum size of the socket buffer
#define BUFFER_SIZE 1024

// Structure to hold the IP address and port of a client
typedef struct {
    int port;
    struct in_addr ip;
} client_info_t;

// Function to handle incoming client connections
void handle_client(int sock) {
    // Get the IP address and port of the client
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    getpeername(sock, (struct sockaddr *)&client_addr, &client_len);

    // Print the client's IP address and port
    printf("Client connected from IP: %s, port: %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read data from the client
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, BUFFER_SIZE, 0);

    // Print the received data
    printf("Received message from client: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(sock, message, strlen(message), 0);

    // Close the socket
    close(sock);
}

// Main function
int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // Bind the socket to a specific IP address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);

    // Handle the incoming connection
    handle_client(client_sock);

    // Close the socket
    close(client_sock);

    return 0;
}