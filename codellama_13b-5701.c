//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: artistic
/*
 * Client Server Application Example
 *
 * A simple client-server application that allows the client to send
 * a message to the server, which will then be echoed back to the client.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_MESSAGE_LENGTH 1024
#define SERVER_PORT 8000
#define SERVER_ADDRESS "127.0.0.1"

int main() {
    // Create a socket for the client
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Set up the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_address.sin_addr);

    // Connect to the server
    if (connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Failed to connect to server");
        return 1;
    }

    // Send a message to the server
    char message[MAX_MESSAGE_LENGTH] = "Hello, server!";
    send(client_socket, message, strlen(message), 0);

    // Receive a message from the server
    char server_response[MAX_MESSAGE_LENGTH];
    recv(client_socket, server_response, MAX_MESSAGE_LENGTH, 0);
    printf("Received response from server: %s\n", server_response);

    // Close the socket
    close(client_socket);

    return 0;
}