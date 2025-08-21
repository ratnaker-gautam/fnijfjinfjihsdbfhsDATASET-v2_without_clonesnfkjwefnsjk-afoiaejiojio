//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define PORT 8080

void error_handling(char* message) {
    perror(message);
    exit(1);
}

int main() {
    int socket_fd, new_socket_fd, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int opt = 1;
    int client_socket_fd;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == 0)
        error_handling("socket failed");

    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error_handling("bind failed");

    if (listen(socket_fd, 3) < 0)
        error_handling("listen");

    addrlen = sizeof(client_addr);

    while (1) {
        new_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (new_socket_fd < 0)
            error_handling("accept");

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(new_socket_fd, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Connection closed by client\n");
                close(new_socket_fd);
                break;
            }

            printf("Received message: %s", buffer);

            if (send(new_socket_fd, buffer, strlen(buffer), 0)!= strlen(buffer))
                error_handling("send");
        }
    }

    close(socket_fd);
    return 0;
}