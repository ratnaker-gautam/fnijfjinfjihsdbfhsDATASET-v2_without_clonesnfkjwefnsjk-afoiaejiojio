//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUF_SIZE 1024
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    int listen_fd, client_fd, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
        error("socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if ((inet_pton(AF_INET, argv[1], &server_addr.sin_addr)) <= 0)
        error("inet_pton");

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
        error("bind");

    if (listen(listen_fd, 5) == -1)
        error("listen");

    while (1) {
        addrlen = sizeof(client_addr);
        if ((client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen)) == -1)
            error("accept");

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUF_SIZE);
            int bytes_received = recv(client_fd, buffer, BUF_SIZE, 0);

            if (bytes_received <= 0) {
                close(client_fd);
                break;
            }

            send(client_fd, buffer, bytes_received, 0);
        }
    }

    close(listen_fd);
    return 0;
}