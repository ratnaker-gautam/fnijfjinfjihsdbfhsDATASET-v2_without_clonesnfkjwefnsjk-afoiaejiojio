//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFSIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    int addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFSIZE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, 5) == -1) {
        fprintf(stderr, "Error listening on socket\n");
        exit(1);
    }

    fprintf(stdout, "Proxy server started on %s:%d\n", argv[1], PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);

        if (conn_fd == -1) {
            fprintf(stderr, "Error accepting connection\n");
            continue;
        }

        fprintf(stdout, "Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFSIZE);
            ssize_t bytes_received = recv(conn_fd, buffer, BUFSIZE, 0);

            if (bytes_received <= 0) {
                fprintf(stderr, "Error receiving data\n");
                break;
            }

            ssize_t bytes_sent = send(conn_fd, buffer, bytes_received, 0);

            if (bytes_sent <= 0) {
                fprintf(stderr, "Error sending data\n");
                break;
            }
        }

        close(conn_fd);
    }

    return 0;
}