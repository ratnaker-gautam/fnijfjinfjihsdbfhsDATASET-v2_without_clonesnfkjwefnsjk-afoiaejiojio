//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: calm
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int client_socket, data_received;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char message[] = "Hello, Server!";

    if (argc != 2) {
        printf("Usage: %s <server_ip_address>\n", argv[0]);
        exit(1);
    }

    // Create a socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        perror("socket failed");
        exit(1);
    }

    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &address.sin_addr);

    // Connect to the server
    if (connect(client_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("connection failed");
        exit(1);
    }

    printf("Connected to server at %s:%d\n", inet_ntoa(address.sin_addr), SERVER_PORT);

    // Send a message to the server
    send(client_socket, message, strlen(message), 0);
    printf("Message sent to server: %s\n", message);

    // Receive a message from the server
    data_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (data_received > 0) {
        printf("Message received from server: %s\n", buffer);
    } else {
        perror("Error receiving data from server");
    }

    // Close the connection
    close(client_socket);

    return 0;
}