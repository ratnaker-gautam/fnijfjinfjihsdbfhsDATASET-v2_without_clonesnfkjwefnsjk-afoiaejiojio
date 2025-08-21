//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int socket_fd, new_socket_fd, client_socket_fd, addrlen, bytes_received;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd == -1) {
        error_handling("socket failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(socket_fd, 5) == -1) {
        error_handling("listen failed");
    }

    printf("Server is listening on port 8080...\n");

    while (1) {
        addrlen = sizeof(client_addr);
        new_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket_fd == -1) {
            error_handling("accept failed");
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            bytes_received = recv(new_socket_fd, buffer, BUFFER_SIZE, 0);

            if (bytes_received <= 0) {
                break;
            }

            printf("Received message: %s\n", buffer);

            send(new_socket_fd, buffer, strlen(buffer), 0);
        }

        close(new_socket_fd);
    }

    close(socket_fd);
    return 0;
}