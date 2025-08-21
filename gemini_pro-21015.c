//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// An introspective echo server that comments on its own behavior
int main() {
    printf("I am socket server, and I'm about to create a socket.\n");
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }
    printf("I've created a socket, and its file descriptor is %d.\n", server_socket);

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);

    printf("I'm about to bind the socket to the address.\n");
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }
    printf("I've bound the socket to the address.\n");

    printf("I'm about to listen for incoming connections.\n");
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }
    printf("I'm listening for incoming connections.\n");

    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);

    printf("I'm about to accept an incoming connection.\n");
    int client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_len);
    if (client_socket == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }
    printf("I've accepted an incoming connection.\n");

    char buffer[1024];
    while (1) {
        printf("I'm about to receive data from the client.\n");
        int num_bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (num_bytes_received == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }
        printf("I've received %d bytes of data from the client.\n", num_bytes_received);

        printf("I'm about to send data back to the client.\n");
        int num_bytes_sent = send(client_socket, buffer, num_bytes_received, 0);
        if (num_bytes_sent == -1) {
            perror("send");
            return EXIT_FAILURE;
        }
        printf("I've sent %d bytes of data back to the client.\n", num_bytes_sent);
    }

    printf("I'm about to close the client socket.\n");
    if (close(client_socket) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }
    printf("I've closed the client socket.\n");

    printf("I'm about to close the server socket.\n");
    if (close(server_socket) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }
    printf("I've closed the server socket.\n");

    printf("I'm finished.\n");
    return EXIT_SUCCESS;
}