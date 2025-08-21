//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5

void error_handling(char *message);

int main() {
    int listen_fd, client_fd;
    struct sockaddr_in listen_addr, client_addr;
    socklen_t client_size;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        error_handling("socket failed");
    }

    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        client_size = sizeof(client_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_size);

        if (client_fd < 0) {
            error_handling("accept");
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        send(client_fd, "Welcome to the server!", strlen("Welcome to the server!"), 0);

        while ((recv(client_fd, buffer, sizeof(buffer), 0)) > 0) {
            printf("Received message: %s\n", buffer);
        }

        close(client_fd);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}