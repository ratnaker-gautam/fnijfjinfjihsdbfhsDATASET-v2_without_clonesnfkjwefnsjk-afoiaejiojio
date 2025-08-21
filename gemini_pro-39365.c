//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

typedef struct {
    int fd;
    struct sockaddr_in addr;
} client_t;

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        client_t client;
        socklen_t len = sizeof(client.addr);
        client.fd = accept(sockfd, (struct sockaddr *)&client.addr, &len);
        if (client.fd < 0) {
            perror("accept");
            exit(1);
        }

        char buf[1024];
        int n = read(client.fd, buf, sizeof(buf));
        if (n < 0) {
            perror("read");
            exit(1);
        }

        buf[n] = '\0';

        char *path = strtok(buf, " ");

        char *content;
        int content_len;

        if (!strcmp(path, "/")) {
            content = "Hello, world!";
            content_len = strlen(content);
        } else if (!strcmp(path, "/about")) {
            content = "This is a simple web server.";
            content_len = strlen(content);
        } else {
            content = "404 Not Found";
            content_len = strlen(content);
        }

        char response[1024];
        sprintf(response, "HTTP/1.1 200 OK\nContent-Length: %d\nContent-Type: text/plain\n\n%s", content_len, content);

        write(client.fd, response, strlen(response));
        close(client.fd);
    }

    close(sockfd);
    return 0;
}