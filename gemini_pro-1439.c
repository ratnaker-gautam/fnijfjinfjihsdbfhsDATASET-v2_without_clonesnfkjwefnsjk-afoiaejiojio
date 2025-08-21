//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: enthusiastic
#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <sys/types.h> 
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int server_socket;
    int client_socket;
    int port_number;
    int bytes_received;
    char server_message[] = "200 OK";
    char request[1024];

    port_number = 8080; // Set the port number to 8080

    server_socket = socket(AF_INET, SOCK_STREAM, 0); // Create a server socket
    if (server_socket < 0) {
        perror("Could not create server socket");
        return -1;
    }

    struct sockaddr_in server_address; // Create a server address structure
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port_number);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) { 
        perror("Could not bind to server address");
        return -1;
    }

    if (listen(server_socket, 5) < 0) { // Listen for incoming connections
        perror("Could not listen for incoming connections");
        return -1;
    }

    printf("Server is listening on port %d\n", port_number); // Let the user know the server is up and running

    while (1) {
        client_socket = accept(server_socket, NULL, NULL); // Accept an incoming connection
        if (client_socket < 0) {
            perror("Could not accept incoming connection");
            continue;
        }

        bytes_received = recv(client_socket, request, 1024, 0); // Receive the request from the client
        if (bytes_received < 0) {
            perror("Could not receive request from client");
            close(client_socket);
            continue;
        }

        // Process the request here

        if (send(client_socket, server_message, strlen(server_message), 0) < 0) { // Send the response to the client
            perror("Could not send response to client");
            close(client_socket);
            continue;
        }

        close(client_socket); // Close the client socket
    }
    return 0;
}