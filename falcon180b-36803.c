//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_REQUEST_LENGTH 4096
#define MAX_RESPONSE_LENGTH 8192

int main(int argc, char *argv[]) {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in proxy_addr;

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &proxy_addr.sin_addr);

    connect(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr));

    char read_buffer[MAX_REQUEST_LENGTH];
    char write_buffer[MAX_RESPONSE_LENGTH];

    while (1) {
        memset(read_buffer, 0, MAX_REQUEST_LENGTH);
        memset(write_buffer, 0, MAX_RESPONSE_LENGTH);

        ssize_t bytes_received = recv(proxy_socket, read_buffer, MAX_REQUEST_LENGTH, 0);
        if (bytes_received <= 0) {
            break;
        }

        char *request_line = strstr(read_buffer, "\r\n\r\n");
        if (request_line == NULL) {
            continue;
        }

        *request_line = '\0';
        request_line += 4;

        char *method = strtok(request_line, " ");
        char *path = strtok(NULL, " ");

        char host[256];
        char port[16];
        sscanf(path, "http://%[^:/]/%s", host, port);

        int client_socket = socket(AF_INET, SOCK_STREAM, 0);

        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(atoi(port));
        inet_pton(AF_INET, host, &client_addr.sin_addr);

        connect(client_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));

        sprintf(write_buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<!DOCTYPE html>\r\n<html>\r\n<head>\r\n<title>Proxy Server</title>\r\n</head>\r\n<body>\r\n<h1>Proxy Server</h1>\r\n</body>\r\n</html>\r\n");

        send(client_socket, write_buffer, strlen(write_buffer), 0);

        close(client_socket);
    }

    close(proxy_socket);

    return 0;
}