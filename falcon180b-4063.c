//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define BUF_SIZE 8192

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        printf("Waiting for connection...\n");
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (client_fd == -1) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUF_SIZE);
            int bytes_received = recv(client_fd, buffer, BUF_SIZE, 0);

            if (bytes_received <= 0) {
                break;
            }

            char *request_line = strstr(buffer, "\r\n\r\n");
            if (request_line!= NULL) {
                *request_line = '\0';
                char *method = strtok(buffer, " ");
                char *path = strtok(NULL, " ");

                printf("Method: %s\nPath: %s\n", method, path);

                char response_header[1024];
                sprintf(response_header, "HTTP/1.1 200 OK\r\nContent-Length: %d\r\n\r\n", strlen(buffer));

                send(client_fd, response_header, strlen(response_header), 0);
                send(client_fd, buffer, strlen(buffer), 0);

                break;
            }
        }

        close(client_fd);
    }

    return 0;
}