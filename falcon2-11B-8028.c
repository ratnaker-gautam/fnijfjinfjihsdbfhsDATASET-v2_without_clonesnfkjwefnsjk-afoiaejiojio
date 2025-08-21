//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define PORT 80
#define MAX_CONNECTIONS 5

int main() {
    int listen_fd, conn_fd, n;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int))) {
        perror("ERROR setting socket option");
        exit(1);
    }

    if (bind(listen_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(listen_fd, MAX_CONNECTIONS) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    printf("Firewall started. Listening on port %d...\n", PORT);

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *) &cli_addr, (socklen_t *) &n);
        if (conn_fd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        if (cli_addr.sin_addr.s_addr == INADDR_ANY) {
            printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
            char buf[256];
            bzero(buf, 256);
            int n = read(conn_fd, buf, 255);
            if (n < 0) {
                perror("ERROR reading from socket");
                exit(1);
            }
            printf("Received: %s\n", buf);

            if (strcmp(buf, "GET /index.html") == 0) {
                if (strstr(buf, "www.google.com")) {
                    printf("Connection from google.com denied\n");
                    close(conn_fd);
                    continue;
                }
                else {
                    printf("Connection from %s:%d allowed\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
                    write(conn_fd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>", 155);
                    close(conn_fd);
                }
            }
            else {
                printf("Connection from %s:%d denied\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
                close(conn_fd);
            }
        }
        else {
            printf("Connection from %s:%d denied\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
            close(conn_fd);
        }
    }

    return 0;
}