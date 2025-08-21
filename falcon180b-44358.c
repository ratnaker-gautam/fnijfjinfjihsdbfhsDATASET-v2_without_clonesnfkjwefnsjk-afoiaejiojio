//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PORT 8080
#define BACKLOG 5
#define TRUE 1
#define FALSE 0
#define MAX_LINE 1024

void error_handling(char* message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_LINE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        error_handling("listen");
    }

    printf("Server is running on port %d\n", PORT);

    while (TRUE) {
        addrlen = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (client_socket < 0) {
            error_handling("accept");
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE) {
            memset(buffer, 0, MAX_LINE);
            if (recv(client_socket, buffer, MAX_LINE, 0) <= 0) {
                error_handling("recv");
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                break;
            }

            send(client_socket, buffer, strlen(buffer), 0);
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}

void error_handling(char* message) {
    perror(message);
    exit(1);
}