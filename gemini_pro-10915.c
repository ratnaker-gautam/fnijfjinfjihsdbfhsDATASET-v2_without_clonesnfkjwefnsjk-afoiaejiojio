//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A simple C client program to send and receive data from a server
int main() {
    // Create a client socket
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        perror("Error creating client socket");
        exit(1);
    }

    // Connect to the server
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    int connection_status = connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    if (connection_status == -1) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send data to the server
    char message[] = "Hello from client";
    int send_status = send(client_socket, message, strlen(message), 0);
    if (send_status == -1) {
        perror("Error sending data to server");
        exit(1);
    }

    // Receive data from the server
    char buffer[1024];
    int receive_status = recv(client_socket, buffer, sizeof(buffer), 0);
    if (receive_status == -1) {
        perror("Error receiving data from server");
        exit(1);
    }

    // Print the data received from the server
    printf("Received data from server: %s", buffer);

    // Close the client socket
    close(client_socket);

    return 0;
}