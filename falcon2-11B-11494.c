//Falcon2-11B DATASET v1.0 Category: Networking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

// Function to handle incoming connections
void handle_connection(int client_socket) {
    char buffer[256];
    int bytes_read;

    while ((bytes_read = recv(client_socket, buffer, 255, 0)) > 0) {
        printf("Received: %s\n", buffer);
    }

    close(client_socket);
}

// Main program
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    int address_size = sizeof(client_address);

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8888); // Port number
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address,
           sizeof(server_address)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    while (1) {
        int client_socket_descriptor = accept(server_socket,
                                           (struct sockaddr *)&client_address,
                                           &address_size);

        // Handle the connection
        if (client_socket_descriptor > 0) {
            handle_connection(client_socket_descriptor);
        }
    }

    close(server_socket);
    return 0;
}