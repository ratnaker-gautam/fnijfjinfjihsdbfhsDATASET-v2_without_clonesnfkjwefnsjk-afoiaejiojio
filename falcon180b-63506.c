//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int listen_socket, client_socket, read_bytes;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("HTTP proxy server started on port %d\n", PORT);

    while (1) {
        socklen_t client_len;
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        char host[1024];
        memset(host, 0, sizeof(host));
        strcat(host, "GET / HTTP/1.1\r\n");
        strcat(host, "Host: ");
        strcat(host, argv[1]);
        strcat(host, "\r\n");
        strcat(host, "Connection: close\r\n\r\n");

        if (send(client_socket, host, strlen(host), 0)!= strlen(host)) {
            printf("Error sending request\n");
            close(client_socket);
            continue;
        }

        memset(buffer, 0, BUFFER_SIZE);
        read_bytes = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (read_bytes <= 0) {
            printf("Error reading response\n");
            close(client_socket);
            continue;
        }

        printf("Received response:\n%s", buffer);

        close(client_socket);
    }

    return 0;
}