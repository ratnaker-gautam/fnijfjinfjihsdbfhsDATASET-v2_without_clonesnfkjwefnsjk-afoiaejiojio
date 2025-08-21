//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 1234
#define MAX_BUFF_SIZE 1024

int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Initialize socket address
    struct sockaddr_in server_address;
    bzero((char *) &server_address, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(SERVER_PORT);

    // Bind the socket to a port
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(server_socket, 5);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket < 0) {
            perror("Error on accepting");
            continue;
        }

        // Receive the message from client
        char message[MAX_BUFF_SIZE];
        bzero(message, MAX_BUFF_SIZE);

        int num_bytes_read = recv(client_socket, message, MAX_BUFF_SIZE, 0);

        if (num_bytes_read < 0) {
            perror("Error on receiving");
            close(client_socket);
            continue;
        }

        // Send the message to all connected clients
        send(client_socket, message, num_bytes_read, 0);

        close(client_socket);
    }

    close(server_socket);
    return 0;
}