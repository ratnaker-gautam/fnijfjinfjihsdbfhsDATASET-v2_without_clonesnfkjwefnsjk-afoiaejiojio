//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_LINE 1024

struct client {
    int sock;
    char ip[16];
    char *request;
};

void handle_request(struct client *client) {
    char *ptr, *token;
    char method[10], path[MAX_LINE], version[10];

    strcpy(method, "GET");
    strcpy(version, "HTTP/1.1");

    ptr = strtok(client->request, " ");
    while (ptr!= NULL) {
        if (strcmp(ptr, "GET") == 0) {
            strcpy(method, ptr);
        } else if (strcmp(ptr, "HTTP/") == 0) {
            strcpy(version, ptr);
        }
        ptr = strtok(NULL, " ");
    }

    token = strtok(client->request, " ");
    while (token!= NULL) {
        if (strcmp(token, "Host") == 0) {
            strcpy(path, token);
            ptr = strchr(path, ':');
            *ptr = '\0';
            strcat(path, "/");
        }
        token = strtok(NULL, " ");
    }

    printf("Method: %s\n", method);
    printf("Path: %s\n", path);
    printf("Version: %s\n", version);
}

int main() {
    int listen_sock, client_sock, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_LINE];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_sock, 5) == -1) {
        perror("listen");
        exit(1);
    }

    printf("HTTP proxy server started on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &addrlen);
        if (client_sock == -1) {
            perror("accept");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        send(client_sock, "HTTP/1.1 200 OK\r\n\r\n", strlen("HTTP/1.1 200 OK\r\n\r\n"), 0);

        while (1) {
            memset(buffer, 0, MAX_LINE);
            if (recv(client_sock, buffer, MAX_LINE, 0) <= 0) {
                break;
            }

            struct client *client = (struct client *)malloc(sizeof(struct client));
            client->sock = client_sock;
            strcpy(client->ip, inet_ntoa(client_addr.sin_addr));
            client->request = strdup(buffer);

            handle_request(client);
        }

        close(client_sock);
    }

    return 0;
}