//Code Llama-13B DATASET v1.0 Category: Networking ; Style: satisfied
/*
* A simple TCP echo server in C.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
    int sock, new_sock;
    socklen_t client_len;
    struct sockaddr_in server, client;
    char buffer[MAX_BUFFER];

    // Create a TCP socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // Bind the socket to an address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) == -1) {
        perror("Listen failed");
        exit(1);
    }

    // Accept an incoming connection
    client_len = sizeof(client);
    if ((new_sock = accept(sock, (struct sockaddr *)&client, &client_len)) == -1) {
        perror("Accept failed");
        exit(1);
    }

    // Receive and echo the message
    if (recv(new_sock, buffer, MAX_BUFFER, 0) == -1) {
        perror("Receive failed");
        exit(1);
    }
    if (send(new_sock, buffer, strlen(buffer), 0) == -1) {
        perror("Send failed");
        exit(1);
    }

    // Close the connection
    close(new_sock);
    close(sock);

    return 0;
}