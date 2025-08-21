//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5
#define MAX_REQUEST_SIZE 1024
#define DOCUMENT_ROOT "/var/www/html"

void handle_request(int client_socket);

int main() {
    int server_socket;
    int client_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        socklen_t client_addr_size = sizeof(client_addr);
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_size)) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        handle_request(client_socket);

        close(client_socket);
    }

    return 0;
}

void handle_request(int client_socket) {
    char request_buffer[MAX_REQUEST_SIZE];
    bzero(request_buffer, MAX_REQUEST_SIZE);

    if (recv(client_socket, request_buffer, MAX_REQUEST_SIZE, 0) <= 0) {
        printf("Error receiving request\n");
        return;
    }

    char *request_method = strtok(request_buffer, " ");
    char *request_path = strtok(NULL, " ");

    if (request_method == NULL || request_path == NULL) {
        send(client_socket, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n", 41, 0);
        return;
    }

    FILE *file;
    char file_path[100];
    sprintf(file_path, "%s/%s", DOCUMENT_ROOT, request_path);

    if ((file = fopen(file_path, "r")) == NULL) {
        send(client_socket, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n", 49, 0);
        return;
    }

    char response_buffer[MAX_REQUEST_SIZE];
    bzero(response_buffer, MAX_REQUEST_SIZE);

    if (fgets(response_buffer, MAX_REQUEST_SIZE, file) == NULL) {
        send(client_socket, "HTTP/1.1 500 Internal Server Error\r\nContent-Length: 0\r\n\r\n", 54, 0);
        return;
    }

    send(client_socket, response_buffer, strlen(response_buffer), 0);

    fclose(file);
}