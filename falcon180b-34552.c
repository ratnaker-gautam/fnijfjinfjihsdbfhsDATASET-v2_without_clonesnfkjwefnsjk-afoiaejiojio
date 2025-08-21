//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_LENGTH 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[MAX_REQUEST_LENGTH];
    char *url;
    int opt = 1;
    int addrlen;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    // Set socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(1);
    }

    // Bind socket to IP and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    // Bind socket to IP and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Server started on port 8080\n");

    while (1) {
        // Accept incoming connections
        addrlen = sizeof(client_addr[0]);
        client_socket[0] = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen);

        if (client_socket[0] < 0) {
            printf("Accept failed\n");
            exit(1);
        } else {
            printf("Client connected\n");
        }

        // Receive request from client
        bzero(buffer, MAX_REQUEST_LENGTH);
        recv(client_socket[0], buffer, MAX_REQUEST_LENGTH, 0);

        // Sanitize URL
        url = strtok(buffer, " ");
        while (url!= NULL) {
            if (isalpha(url[0]) || isdigit(url[0])) {
                printf("%s\n", url);
            } else {
                printf("Invalid URL: %s\n", url);
            }

            url = strtok(NULL, " ");
        }

        // Close client socket
        close(client_socket[0]);
    }

    return 0;
}