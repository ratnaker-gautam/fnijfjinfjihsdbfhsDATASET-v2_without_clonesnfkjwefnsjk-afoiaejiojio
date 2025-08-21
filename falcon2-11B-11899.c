//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    int listen_socket, new_socket, len;
    struct sockaddr_in server, client;
    struct hostent *server_host;

    // Create a socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server's address structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(listen_socket, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding to socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(listen_socket, 5);

    printf("Listening for connections...\n");

    // Accept a new connection
    new_socket = accept(listen_socket, (struct sockaddr *)&client, &len);
    if (new_socket < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Set up the server's address structure
    server_host = gethostbyname("localhost");
    if (server_host == NULL) {
        perror("Error getting local hostname");
        exit(1);
    }

    // Create a new socket for the client
    new_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (new_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the client
    if (connect(new_socket, (struct sockaddr *)&client, sizeof(client)) < 0) {
        perror("Error connecting to socket");
        exit(1);
    }

    // Send data to the client
    len = strlen("Hello, world!");
    if (send(new_socket, "Hello, world!", len, 0) < 0) {
        perror("Error sending data to socket");
        exit(1);
    }

    // Receive data from the client
    bzero(&server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("localhost");
    server.sin_port = htons(8080);
    if (connect(new_socket, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error connecting to socket");
        exit(1);
    }

    // Receive data from the client
    len = recv(new_socket, "data", sizeof("data"), 0);
    if (len < 0) {
        perror("Error receiving data from socket");
        exit(1);
    }

    // Close the sockets
    close(listen_socket);
    close(new_socket);

    return 0;
}