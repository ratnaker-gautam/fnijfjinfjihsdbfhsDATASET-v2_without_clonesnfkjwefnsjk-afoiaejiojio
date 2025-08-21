//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFSIZE 1024

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buff[BUFFSIZE];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    if (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listenfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &clilen);
        if (connfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        char *host = NULL;
        char *path = NULL;
        char *method = NULL;

        while (1) {
            memset(buff, 0, BUFFSIZE);
            int n = recv(connfd, buff, BUFFSIZE - 1, 0);
            if (n <= 0) {
                break;
            }

            if (strncmp(buff, "GET ", 4) == 0) {
                char *p = strchr(buff, ' ');
                *p = '\0';
                path = strdup(p + 1);

                char *host_start = strstr(buff, "Host: ");
                if (host_start != NULL) {
                    char *p = strchr(host_start, '\n');
                    *p = '\0';
                    host = strdup(host_start + 6);
                }

                method = "GET";
            } else if (strncmp(buff, "POST ", 5) == 0) {
                char *p = strchr(buff, ' ');
                *p = '\0';
                path = strdup(p + 1);

                char *host_start = strstr(buff, "Host: ");
                if (host_start != NULL) {
                    char *p = strchr(host_start, '\n');
                    *p = '\0';
                    host = strdup(host_start + 6);
                }

                method = "POST";
            } else {
                break;
            }
        }

        if (host == NULL || path == NULL) {
            send(connfd, "HTTP/1.1 400 Bad Request\r\n\r\n", 28, 0);
            close(connfd);
            continue;
        }

        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd == -1) {
            perror("socket");
            exit(EXIT_FAILURE);
        }

        struct sockaddr_in remote_addr;
        memset(&remote_addr, 0, sizeof(remote_addr));
        remote_addr.sin_family = AF_INET;
        remote_addr.sin_addr.s_addr = inet_addr(host);
        remote_addr.sin_port = htons(80);

        if (connect(sockfd, (struct sockaddr *) &remote_addr, sizeof(remote_addr)) == -1) {
            perror("connect");
            exit(EXIT_FAILURE);
        }

        char request[BUFFSIZE];
        snprintf(request, BUFFSIZE, "%s %s HTTP/1.1\r\nHost: %s\r\n\r\n", method, path, host);

        send(sockfd, request, strlen(request), 0);

        while (1) {
            memset(buff, 0, BUFFSIZE);
            int n = recv(sockfd, buff, BUFFSIZE - 1, 0);
            if (n <= 0) {
                break;
            }

            send(connfd, buff, n, 0);
        }

        close(sockfd);
        close(connfd);
    }

    close(listenfd);
    return 0;
}