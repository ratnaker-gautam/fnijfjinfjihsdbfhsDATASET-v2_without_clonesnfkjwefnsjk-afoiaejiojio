//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_LINE 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char line[MAX_LINE];
    int addrlen = sizeof(client_addr);
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if(listen(server_socket, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while(1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addrlen);
        if(client_socket == -1) {
            perror("accept");
            exit(1);
        }

        memset(line, 0, MAX_LINE);
        recv(client_socket, line, MAX_LINE, 0);

        if(strcmp(line, "GET / HTTP/1.1") == 0) {
            send(client_socket, response, strlen(response), 0);
        } else {
            send(client_socket, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\nContent-Length: 0\r\nConnection: close\r\n\r\n", strlen("HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), 0);
        }

        close(client_socket);
    }

    return 0;
}