//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_REQUEST_SIZE 1024
#define RESPONSE_HEADER "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n"

void handle_request(int client_socket) {
    char request[MAX_REQUEST_SIZE];
    memset(request, 0, sizeof(request));

    int bytes_received = recv(client_socket, request, MAX_REQUEST_SIZE, 0);

    if (bytes_received <= 0) {
        close(client_socket);
        return;
    }

    printf("Received request: %s\n", request);

    char response[MAX_REQUEST_SIZE];
    memset(response, 0, sizeof(response));

    snprintf(response, sizeof(response), RESPONSE_HEADER, strlen(request));
    strcat(response, request);

    send(client_socket, response, strlen(response), 0);

    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        handle_request(client_socket);
    }

    return 0;
}