//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_REQUEST_LENGTH 1024
#define DOCUMENT_ROOT "./public"

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, 10) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Web server started on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        char request[MAX_REQUEST_LENGTH];
        memset(request, 0, MAX_REQUEST_LENGTH);
        int bytes_received = recv(client_socket, request, MAX_REQUEST_LENGTH, 0);
        if (bytes_received <= 0) {
            printf("Error receiving request\n");
            close(client_socket);
            continue;
        }

        printf("Received request: %s\n", request);

        char method[10];
        char uri[MAX_REQUEST_LENGTH];
        char version[10];
        sscanf(request, "%s %s %s", method, uri, version);

        if (strcmp(method, "GET")!= 0) {
            send_response(client_socket, "405 Method Not Allowed", "");
            close(client_socket);
            continue;
        }

        char file_path[MAX_REQUEST_LENGTH];
        sprintf(file_path, "%s/%s", DOCUMENT_ROOT, uri);

        FILE *file = fopen(file_path, "r");
        if (file == NULL) {
            send_response(client_socket, "404 Not Found", "");
            close(client_socket);
            continue;
        }

        fseek(file, 0, SEEK_END);
        int file_size = ftell(file);
        fseek(file, 0, SEEK_SET);

        char *file_content = (char *)malloc(file_size + 1);
        fread(file_content, file_size, 1, file);
        fclose(file);

        send_response(client_socket, "200 OK", file_content);
        free(file_content);
        close(client_socket);
    }

    return 0;
}

void send_response(int socket, char *status_code, char *body) {
    char response[MAX_REQUEST_LENGTH];
    sprintf(response, "HTTP/1.1 %s\r\nContent-Length: %d\r\n\r\n%s", status_code, strlen(body), body);

    send(socket, response, strlen(response), 0);
}