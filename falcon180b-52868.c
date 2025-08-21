//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in proxy_addr;
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(8080);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr));
    listen(proxy_socket, MAX_CLIENTS);

    printf("Cyberpunk HTTP Proxy listening on port 8080...\n");

    while (1) {
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection!\n");
            continue;
        }

        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Error receiving data from client!\n");
            close(client_socket);
            continue;
        }

        char *request_line = strstr(buffer, "\r\n\r\n");
        if (request_line == NULL) {
            printf("Invalid request!\n");
            close(client_socket);
            continue;
        }

        *request_line = '\0';
        request_line += 4;

        char *method, *path, *version;
        sscanf(buffer, "%s %s %s", method, path, version);

        if (strcmp(method, "GET")!= 0) {
            printf("Only GET requests are supported!\n");
            close(client_socket);
            continue;
        }

        char host[256];
        int port;
        sscanf(path, "http://%[^:]:%d%s", host, &port, version);

        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, host, &server_addr.sin_addr);

        connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

        send(server_socket, buffer, strlen(buffer), 0);

        char response[BUFFER_SIZE];
        memset(response, 0, BUFFER_SIZE);

        while (1) {
            bytes_received = recv(server_socket, response, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Error receiving data from server!\n");
                close(client_socket);
                close(server_socket);
                break;
            }

            send(client_socket, response, bytes_received, 0);

            if (strstr(response, "\r\n\r\n")!= NULL) {
                break;
            }
        }

        close(client_socket);
        close(server_socket);
    }

    return 0;
}