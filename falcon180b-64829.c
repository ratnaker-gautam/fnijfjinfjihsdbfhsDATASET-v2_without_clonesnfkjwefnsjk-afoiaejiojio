//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define SERVER_ADDRESS "127.0.0.1"

char *response_headers = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n";

void send_response(int client_socket) {
    send(client_socket, response_headers, strlen(response_headers), 0);
}

void handle_request(int client_socket) {
    char request[BUFFER_SIZE];
    memset(request, 0, BUFFER_SIZE);

    recv(client_socket, request, BUFFER_SIZE, 0);

    if (strstr(request, "GET / HTTP/1.1")) {
        send_response(client_socket);
        send(client_socket, "<!DOCTYPE html>\n<html>\n<head>\n<title>Sherlock Holmes Simple Web Server</title>\n</head>\n<body>\n<h1>Welcome to Sherlock Holmes Simple Web Server</h1>\n</body>\n</html>", strlen("<!DOCTYPE html>\n<html>\n<head>\n<title>Sherlock Holmes Simple Web Server</title>\n</head>\n<body>\n<h1>Welcome to Sherlock Holmes Simple Web Server</h1>\n</body>\n</html>"), 0);
    } else {
        send_response(client_socket);
        send(client_socket, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<!DOCTYPE html>\n<html>\n<head>\n<title>Sherlock Holmes Simple Web Server</title>\n</head>\n<body>\n<h1>404 Not Found</h1>\n</body>\n</html>", strlen("<!DOCTYPE html>\n<html>\n<head>\n<title>Sherlock Holmes Simple Web Server</title>\n</head>\n<body>\n<h1>404 Not Found</h1>\n</body>\n</html>"), 0);
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_socket, 10);

    printf("Sherlock Holmes Simple Web Server is listening on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        printf("Client connected\n");

        handle_request(client_socket);

        close(client_socket);
    }

    return 0;
}