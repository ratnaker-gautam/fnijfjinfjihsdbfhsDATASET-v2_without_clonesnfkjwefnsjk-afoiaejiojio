//Falcon2-11B DATASET v1.0 Category: Networking ; Style: synchronous
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int server_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t len = sizeof(serv_addr);
    char buf[1024];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        conn_fd = accept(server_fd, (struct sockaddr *)&cli_addr, &len);
        if (conn_fd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted from %s\n", inet_ntoa(cli_addr.sin_addr));
        int n = recv(conn_fd, buf, sizeof(buf), 0);
        if (n <= 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("%s\n", buf);

        send(conn_fd, buf, n, 0);
        close(conn_fd);
    }

    close(server_fd);
    return 0;
}