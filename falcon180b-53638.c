//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char **argv) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen failed");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (client_fd < 0) {
            error_handling("accept failed");
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(client_fd, buffer, sizeof(buffer), 0) <= 0) {
                error_handling("recv failed");
            }

            printf("Received message: %s\n", buffer);

            if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
                error_handling("send failed");
            }
        }

        close(client_fd);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}