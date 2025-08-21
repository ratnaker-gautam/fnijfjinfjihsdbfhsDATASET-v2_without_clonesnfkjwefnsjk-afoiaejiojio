//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080
#define BACKLOG 5

void error_handling(char *message);

int main(int argc, char **argv) {
    int listen_fd, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1) {
        error_handling("socket failed");
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_fd, BACKLOG) < 0) {
        error_handling("listen");
    }

    while (1) {
        new_socket = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket < 0) {
            error_handling("accept");
        }

        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        int bytes_received = recv(new_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            error_handling("recv");
        }

        printf("Received message: %s\n", buffer);

        send(new_socket, "Message received", strlen("Message received"), 0);

        close(new_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}