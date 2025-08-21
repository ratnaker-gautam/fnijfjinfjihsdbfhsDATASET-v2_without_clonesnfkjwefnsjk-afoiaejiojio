//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE    1
#define FALSE   0
#define PORT    8080

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[1024];
    int bytes_received;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        fprintf(stderr, "socket failed\n");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, 5) == -1) {
        fprintf(stderr, "listen failed\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        addr_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket == -1) {
            fprintf(stderr, "accept failed\n");
            exit(EXIT_FAILURE);
        }

        fprintf(stdout, "Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE) {
            bytes_received = recv(client_socket, buffer, 1024, 0);
            if (bytes_received <= 0) {
                fprintf(stdout, "Client disconnected\n");
                break;
            }

            fprintf(stdout, "Received message: %s", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0)!= strlen(buffer)) {
                fprintf(stderr, "send failed\n");
                exit(EXIT_FAILURE);
            }
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}