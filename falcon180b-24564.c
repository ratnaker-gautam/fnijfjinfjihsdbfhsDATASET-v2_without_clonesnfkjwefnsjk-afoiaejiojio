//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_REQUEST_LENGTH 1024
#define SERVER_NAME "Simple Web Server"
#define CONTENT_TYPE "text/html"
#define HTTP_OK "HTTP/1.0 200 OK\r\n"
#define HTTP_NOT_FOUND "HTTP/1.0 404 Not Found\r\n"

void send_response(int client_socket, char *response) {
    send(client_socket, response, strlen(response), 0);
}

void handle_request(int client_socket, char *request) {
    char *uri = strstr(request, "GET /");
    if (uri == NULL) {
        send_response(client_socket, HTTP_NOT_FOUND);
        return;
    }
    uri += strlen("GET /");
    if (strcmp(uri, "") == 0) {
        send_response(client_socket, "Hello, World!");
    } else {
        send_response(client_socket, HTTP_NOT_FOUND);
    }
}

int main() {
    int server_socket, client_socket, valread;
    struct sockaddr_in address;
    char buffer[MAX_REQUEST_LENGTH];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Waiting for connection...\n");
        valread = accept(server_socket, (struct sockaddr *)&address, sizeof(address));
        if (valread < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted.\n");
        while (1) {
            bzero(buffer, MAX_REQUEST_LENGTH);
            valread = recv(client_socket, buffer, MAX_REQUEST_LENGTH, 0);
            if (valread <= 0) {
                printf("Connection closed.\n");
                break;
            }

            handle_request(client_socket, buffer);
        }
        close(client_socket);
    }

    return 0;
}