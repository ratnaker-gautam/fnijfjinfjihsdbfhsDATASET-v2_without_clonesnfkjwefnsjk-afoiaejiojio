//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int n;
    char buffer[BUFFER_SIZE];

    // Create a socket for both server and client
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating server socket");
        exit(1);
    }

    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating client socket");
        exit(1);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the specified address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Server is listening...\n");

    // Accept a connection from a client
    if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&n)) < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    printf("Connected to client!\n");

    // Receive data from the client
    while (1) {
        n = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (n < 0) {
            perror("Error receiving data");
            break;
        }

        printf("Received: %s\n", buffer);

        // Send some random data back to the client
        srand(time(NULL));
        sprintf(buffer, "Random data sent: %d\n", rand());
        n = send(client_socket, buffer, strlen(buffer), 0);
        if (n < 0) {
            perror("Error sending data");
            break;
        }
    }

    // Close the client socket
    close(client_socket);

    printf("Client disconnected\n");

    // Close the server socket
    close(server_socket);

    printf("Server closed\n");

    return 0;
}