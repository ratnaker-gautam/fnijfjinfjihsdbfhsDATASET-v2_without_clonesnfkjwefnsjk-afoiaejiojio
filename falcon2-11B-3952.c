//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTION 10

int main(int argc, char *argv[]) {
    // Create a TCP/IP socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Configure the socket
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(12345);
    int bind_result = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (bind_result == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    int listen_result = listen(server_socket, MAX_CONNECTION);
    if (listen_result == -1) {
        perror("Error listening on socket");
        exit(1);
    }

    // Accept incoming connections
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_len);
    if (client_socket == -1) {
        perror("Error accepting connection");
        exit(1);
    }

    // Send data to the client
    char buffer[1024];
    int bytes_sent = send(client_socket, "Hello, Client!", strlen("Hello, Client!"), 0);
    if (bytes_sent == -1) {
        perror("Error sending data");
        exit(1);
    }

    // Close the socket
    close(client_socket);
    close(server_socket);

    return 0;
}