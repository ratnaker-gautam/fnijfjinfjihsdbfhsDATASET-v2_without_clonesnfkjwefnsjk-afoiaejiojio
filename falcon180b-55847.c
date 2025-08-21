//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024
#define DELIM "\r\n"

void error_handling(char* message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_LINE];

    if (argc!= 2) {
        printf("Usage:./server <IP Address>\n");
        exit(0);
    }

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        error_handling("listen");
    }

    while (TRUE) {
        printf("Waiting for a connection...\n");
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);

        if (client_socket < 0) {
            error_handling("accept");
        }

        printf("Connection accepted\n");

        while (TRUE) {
            memset(buffer, 0, MAX_LINE);
            if (recv(client_socket, buffer, MAX_LINE, 0) <= 0) {
                error_handling("recv");
            }

            printf("Received: %s", buffer);

            if (strcmp(buffer, "bye") == 0) {
                break;
            }
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}

void error_handling(char* message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(0);
}