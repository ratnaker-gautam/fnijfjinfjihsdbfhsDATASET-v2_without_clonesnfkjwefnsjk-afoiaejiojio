//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        error_handling("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, 5) < 0) {
        error_handling("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        socklen_t client_size;
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size);
        if (client_socket < 0) {
            error_handling("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted\n");

        while (1) {
            memset(buffer, 0, MAX);
            if (recv(client_socket, buffer, MAX, 0) <= 0) {
                error_handling("recv");
                exit(EXIT_FAILURE);
            }

            printf("Message received: %s\n", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
                error_handling("send");
                exit(EXIT_FAILURE);
            }
        }

        close(client_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}