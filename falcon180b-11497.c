//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 12345
#define BACKLOG 10
#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_DATA_SIZE];
    int maxfd;
    fd_set master_fds, read_fds;

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sockfd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    FD_SET(sockfd, &master_fds);
    maxfd = sockfd;

    while (TRUE) {
        read_fds = master_fds;

        if (select(maxfd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            perror("select");
            exit(1);
        }

        for (int i = 0; i <= maxfd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == sockfd) {
                    new_socket = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
                    if (new_socket < 0) {
                        perror("accept");
                        exit(1);
                    }
                    FD_SET(new_socket, &master_fds);
                    maxfd = maxfd > new_socket? maxfd : new_socket;
                    printf("New client connected, socket fd is %d\n", new_socket);
                } else {
                    memset(buffer, 0, sizeof(buffer));
                    int bytes_received = recv(i, buffer, MAX_DATA_SIZE, 0);
                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                        printf("Client disconnected, socket fd is %d\n", i);
                    } else {
                        printf("Received message from client: %s", buffer);
                    }
                }
            }
        }
    }

    return 0;
}