//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

int main() {
    int server_socket, client_socket, port_number, n;
    char server_message[256] = "Hello, world!";
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_size;

    // Seed the random number generator.
    srandom(time(NULL));

    // Create the server socket.
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    // Set the server address.
    port_number = random() % 65535; // Generate a random port number.
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port_number); 

    // Bind the server socket to the server address.
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections.
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return 1;
    }

    // Accept an incoming connection.
    client_address_size = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_size);
    if (client_socket == -1) {
        perror("accept");
        return 1;
    }

    // Send a message to the client.
    n = send(client_socket, server_message, strlen(server_message), 0);
    if (n == -1) {
        perror("send");
        return 1;
    }

    // Close the client socket.
    close(client_socket);

    // Close the server socket.
    close(server_socket);

    return 0;
}