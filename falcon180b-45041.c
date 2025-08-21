//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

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

    while (1) {
        socklen_t client_size = sizeof(client_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_size);

        if (client_fd < 0) {
            error_handling("accept failed");
        }

        send(client_fd, "Welcome to the surreal world of programming!\n", strlen("Welcome to the surreal world of programming!\n"), 0);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_fd, buffer, BUFFER_SIZE, 0) <= 0) {
                close(client_fd);
                break;
            }

            printf("Client: %s\n", buffer);
        }
    }

    close(listen_fd);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}