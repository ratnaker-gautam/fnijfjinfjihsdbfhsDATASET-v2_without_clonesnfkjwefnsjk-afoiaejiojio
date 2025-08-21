//Falcon-180B DATASET v1.0 Category: Networking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 5

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[1024];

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
        error_handling("listen failed");
    }

    while (1) {
        addr_size = sizeof(client_addr);
        new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);

        if (new_socket == -1) {
            error_handling("accept failed");
        }

        printf("New client connected\n");

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(new_socket, buffer, sizeof(buffer), 0) <= 0) {
                error_handling("recv failed");
            }

            printf("Received message: %s\n", buffer);

            if (send(new_socket, buffer, strlen(buffer), 0) <= 0) {
                error_handling("send failed");
            }

            if (strcmp(buffer, "bye") == 0) {
                break;
            }
        }

        close(new_socket);
    }

    close(listen_socket);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}