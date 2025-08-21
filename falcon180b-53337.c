//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int create_socket() {
    int socket_fd;

    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error_handling("socket failed");
    }

    return socket_fd;
}

int bind_socket(int socket_fd, struct sockaddr_in *server_addr) {
    if (bind(socket_fd, (struct sockaddr *)server_addr, sizeof(struct sockaddr_in)) == -1) {
        error_handling("bind failed");
    }

    return 0;
}

int listen_socket(int socket_fd) {
    if (listen(socket_fd, BACKLOG) == -1) {
        error_handling("listen failed");
    }

    return 0;
}

int accept_socket(int socket_fd, struct sockaddr_in *client_addr) {
    socklen_t addr_size = sizeof(struct sockaddr_in);

    if ((socket_fd = accept(socket_fd, (struct sockaddr *)client_addr, &addr_size)) == -1) {
        error_handling("accept failed");
    }

    return socket_fd;
}

int send_data(int socket_fd, char *buffer, int buffer_size) {
    int sent_bytes = send(socket_fd, buffer, buffer_size, 0);

    if (sent_bytes == -1) {
        error_handling("send failed");
    }

    return sent_bytes;
}

int receive_data(int socket_fd, char *buffer, int buffer_size) {
    int received_bytes = recv(socket_fd, buffer, buffer_size, 0);

    if (received_bytes == -1) {
        error_handling("recv failed");
    }

    return received_bytes;
}

int main() {
    int socket_fd, client_socket_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    if ((socket_fd = create_socket()) == -1) {
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind_socket(socket_fd, &server_addr) == -1) {
        return 1;
    }

    if (listen_socket(socket_fd) == -1) {
        return 1;
    }

    while (1) {
        if ((client_socket_fd = accept_socket(socket_fd, &client_addr)) == -1) {
            return 1;
        }

        sprintf(buffer, "Welcome to the server, client IP: %s, port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        send_data(client_socket_fd, buffer, strlen(buffer));

        close(client_socket_fd);
    }

    return 0;
}