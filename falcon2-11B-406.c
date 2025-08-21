//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the server socket
int server_socket;

// Function to receive data from client
void receive_data(int client_socket) {
    char buffer[100];
    printf("Waiting for data from client...\n");
    int num_bytes = recv(client_socket, buffer, sizeof(buffer), 0);
    printf("Received %d bytes: %s\n", num_bytes, buffer);
    printf("Sending acknowledgement to client...\n");
    send(client_socket, "ACK", 3, 0);
}

// Function to send data to client
void send_data(int client_socket, char* data) {
    printf("Sending data to client...\n");
    send(client_socket, data, strlen(data), 0);
}

// Main function
int main(int argc, char *argv[]) {
    // Create server socket
    if (socket(AF_INET, SOCK_STREAM, 0) < 0) {
        printf("Error creating server socket\n");
        return -1;
    }
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        printf("Error creating server socket\n");
        return -1;
    }

    // Set up server socket
    struct sockaddr_in server_address;
    memset((char*) &server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8888);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address)) < 0) {
        printf("Error binding server socket\n");
        return -1;
    }
    if (listen(server_socket, 5) < 0) {
        printf("Error listening on server socket\n");
        return -1;
    }
    printf("Server is ready to receive\n");

    // Accept client connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
        printf("Error accepting client connection\n");
        return -1;
    }
    printf("Connected to client\n");

    // Receive data from client
    receive_data(client_socket);

    // Send data to client
    char* data = "Hello, client!\n";
    send_data(client_socket, data);

    // Close connection
    close(client_socket);
    close(server_socket);

    return 0;
}