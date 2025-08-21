//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define MAX_REQUEST_LENGTH 1024
#define MAX_RESPONSE_LENGTH 8192

char *response_headers = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n";

void handle_request(int client_socket) {
    char request[MAX_REQUEST_LENGTH];
    char response[MAX_RESPONSE_LENGTH];
    int bytes_received = 0;

    memset(request, 0, sizeof(request));
    memset(response, 0, sizeof(response));

    while ((bytes_received = recv(client_socket, request + bytes_received, MAX_REQUEST_LENGTH - bytes_received, 0)) > 0) {
        if (bytes_received == 0) {
            break;
        }
    }

    if (strncmp(request, "GET /", 5) == 0) {
        sprintf(response, "Hello, world! ");
    } else {
        sprintf(response, "404 Not Found");
    }

    send(client_socket, response_headers, strlen(response_headers), 0);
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
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("New connection from %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        handle_request(client_socket);
    }

    return 0;
}