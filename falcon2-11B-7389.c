//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in server, client;
    int addrlen = sizeof(client);

    // Create a socket
    if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        fprintf(stderr, "Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(5000);

    // Bind to the address
    if (bind(listen_sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        fprintf(stderr, "Error binding to address\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 5) == -1) {
        fprintf(stderr, "Error listening for connections\n");
        exit(EXIT_FAILURE);
    }

    // Accept a new connection
    if ((client_sock = accept(listen_sock, (struct sockaddr *)&client, &addrlen)) == -1) {
        fprintf(stderr, "Error accepting connection\n");
        exit(EXIT_FAILURE);
    }

    // Receive message from client
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    if (recv(client_sock, buf, sizeof(buf), 0) == -1) {
        fprintf(stderr, "Error receiving message\n");
        exit(EXIT_FAILURE);
    }

    // Send message back to client
    if (send(client_sock, buf, sizeof(buf), 0) == -1) {
        fprintf(stderr, "Error sending message\n");
        exit(EXIT_FAILURE);
    }

    // Close the connection
    if (close(client_sock) == -1) {
        fprintf(stderr, "Error closing connection\n");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    if (close(listen_sock) == -1) {
        fprintf(stderr, "Error closing socket\n");
        exit(EXIT_FAILURE);
    }

    // Exit the program
    exit(EXIT_SUCCESS);
}