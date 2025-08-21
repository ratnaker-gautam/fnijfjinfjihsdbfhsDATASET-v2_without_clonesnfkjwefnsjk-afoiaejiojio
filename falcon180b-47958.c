//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 65535
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [IP Address]\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    int sock_fd;
    struct sockaddr_in server_addr;
    int opt = 1;
    int max_fd, client_fd;
    fd_set master_fds, read_fds;

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);
    server_addr.sin_port = htons(0);

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    if (setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        printf("Error setting socket option\n");
        return 1;
    }

    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(sock_fd, MAX_PORTS) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);
    FD_SET(sock_fd, &master_fds);
    max_fd = sock_fd;

    while (1) {
        read_fds = master_fds;
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select\n");
            return 1;
        }

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == sock_fd) {
                    struct sockaddr_in client_addr;
                    socklen_t addr_size = sizeof(client_addr);
                    client_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &addr_size);
                    if (client_fd == -1) {
                        printf("Error accepting connection\n");
                        return 1;
                    }
                    FD_SET(client_fd, &master_fds);
                    if (client_fd > max_fd) {
                        max_fd = client_fd;
                    }
                    printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                } else {
                    char buffer[BUFFER_SIZE];
                    int bytes_received = recv(i, buffer, BUFFER_SIZE, 0);
                    if (bytes_received <= 0) {
                        printf("Client disconnected\n");
                        close(i);
                        FD_CLR(i, &master_fds);
                    } else {
                        printf("Received %d bytes from %d\n", bytes_received, i);
                    }
                }
            }
        }
    }

    return 0;
}