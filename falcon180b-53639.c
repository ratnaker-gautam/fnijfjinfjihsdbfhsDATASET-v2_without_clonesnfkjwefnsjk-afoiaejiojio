//Falcon-180B DATASET v1.0 Category: Networking ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 100
#define MAX_REQUEST_SIZE 1024
#define MAX_RESPONSE_SIZE 8192

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_REQUEST_SIZE];
    char response[MAX_RESPONSE_SIZE];
    int addrlen;
    int opt = 1;
    int client_count = 0;

    if (argc!= 2) {
        printf("Usage:./server <IP>\n");
        exit(1);
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        printf("Invalid IP address\n");
        exit(1);
    }

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on %s:%d\n", argv[1], PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if (client_count >= MAX_CLIENTS) {
            send(client_socket, "Server is full\n", strlen("Server is full\n"), 0);
            close(client_socket);
            continue;
        }

        client_count++;
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_REQUEST_SIZE);
            if (recv(client_socket, buffer, MAX_REQUEST_SIZE, 0) <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                client_count--;
                break;
            }

            printf("Request received: %s", buffer);

            strcat(response, "HTTP/1.1 200 OK\r\n");
            strcat(response, "Content-Type: text/html\r\n");
            strcat(response, "Content-Length: 1024\r\n");
            strcat(response, "\r\n");
            strcat(response, "<html><body><h1>Hello, World!</h1></body></html>");

            send(client_socket, response, strlen(response), 0);
        }
    }

    close(server_socket);
    return 0;
}