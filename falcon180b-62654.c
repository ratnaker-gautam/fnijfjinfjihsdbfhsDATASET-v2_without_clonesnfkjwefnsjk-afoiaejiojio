//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define DOCUMENT_ROOT "./"

int main(int argc, char **argv) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    char client_ip[INET_ADDRSTRLEN];
    char request[MAX_REQUEST_SIZE];
    char *uri, *filename, *extension;
    FILE *fp;
    int content_length;
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        socklen_t client_len = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (conn_fd == -1) {
            perror("accept");
            continue;
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Connection from %s\n", client_ip);

        while (1) {
            memset(request, 0, MAX_REQUEST_SIZE);
            if (recv(conn_fd, request, MAX_REQUEST_SIZE, 0) <= 0) {
                break;
            }

            uri = strstr(request, "GET /");
            if (!uri) {
                continue;
            }

            uri += 5; // skip "GET /"
            filename = strsep(&uri, " ");
            extension = strrchr(filename, '.');

            if (!extension) {
                extension = ".html";
            }

            sprintf(buffer, "%s%s", DOCUMENT_ROOT, filename);
            fp = fopen(buffer, "r");
            if (!fp) {
                sprintf(request, "HTTP/1.0 404 Not Found\r\nContent-Length: %d\r\n\r\n", strlen("404 Not Found"));
            } else {
                fseek(fp, 0, SEEK_END);
                content_length = ftell(fp);
                rewind(fp);

                sprintf(request, "HTTP/1.0 200 OK\r\nContent-Type: text/%s\r\nContent-Length: %d\r\n\r\n", extension, content_length);

                while (fgets(buffer, 1024, fp)) {
                    send(conn_fd, buffer, strlen(buffer), 0);
                }
            }

            fclose(fp);
            break;
        }

        close(conn_fd);
    }

    return 0;
}