//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[1024];

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
        error("socket failed");

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("bind failed");

    if (listen(listen_fd, 3) < 0)
        error("listen");

    while (1) {
        printf("Waiting for connections...\n");
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = 0;
        socklen_t addr_size = sizeof(cli_addr);

        conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, &addr_size);

        if (conn_fd < 0)
            error("accept");

        printf("Connection accepted\n");

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            ssize_t bytes_received = recv(conn_fd, buffer, sizeof(buffer), 0);

            if (bytes_received == 0) {
                printf("Client disconnected\n");
                break;
            }

            if (bytes_received < 0)
                error("recv");

            printf("Received message: %s\n", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0) < 0)
                error("send");
        }

        close(conn_fd);
    }

    return 0;
}