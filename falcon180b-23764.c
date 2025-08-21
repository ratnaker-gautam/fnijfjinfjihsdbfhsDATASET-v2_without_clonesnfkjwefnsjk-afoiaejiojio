//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024
#define MAX_REQUESTS 100

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_LINE];
    int n, i = 0;
    char *request[MAX_REQUESTS];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(listen_socket, 5);

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);

        if (client_socket < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        send(client_socket, "HTTP/1.1 200 OK\r\n\r\n", strlen("HTTP/1.1 200 OK\r\n\r\n"), 0);

        while ((n = recv(client_socket, buffer, MAX_LINE, 0)) > 0) {
            buffer[n] = '\0';

            if (i >= MAX_REQUESTS) {
                printf("Too many requests\n");
                close(client_socket);
                exit(1);
            }

            request[i] = malloc(n + 1);
            strcpy(request[i], buffer);
            i++;
        }

        close(client_socket);

        for (int j = 0; j < i; j++) {
            printf("Request %d: %s\n", j + 1, request[j]);
        }

        for (int j = 0; j < i; j++) {
            free(request[j]);
        }

        i = 0;
    }

    return 0;
}