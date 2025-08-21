//Falcon-180B DATASET v1.0 Category: Firewall ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_LINE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        error("socket failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("bind failed");
    }

    if (listen(listen_socket, 5) == -1) {
        error("listen");
    }

    printf("Firewall listening on port %d\n", PORT);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(listen_socket, buffer, MAX_LINE, 0);
        if (bytes_received <= 0) {
            continue;
        }

        char *request_line = strtok(buffer, "\r\n");
        if (request_line == NULL) {
            continue;
        }

        char *method = strtok(request_line, " ");
        char *uri = strtok(NULL, " ");

        if (strcmp(method, "GET")!= 0 || strcmp(uri, "/")!= 0) {
            send(client_socket, "HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\n\r\n", strlen("HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\n\r\n"), 0);
            close(client_socket);
            continue;
        }

        send(client_socket, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n"), 0);
        close(client_socket);
    }

    return 0;
}