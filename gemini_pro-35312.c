//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFF_SIZE 1024

int main() {
    int sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in saddr;
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(8080);
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);

    int b = bind(sfd, (struct sockaddr *) &saddr, sizeof(saddr));
    if (b < 0) {
        perror("bind");
        exit(1);
    }

    int l = listen(sfd, 5);
    if (l < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        struct sockaddr_in caddr;
        socklen_t clen = sizeof(caddr);
        int cfd = accept(sfd, (struct sockaddr *) &caddr, &clen);
        if (cfd < 0) {
            perror("accept");
            continue;
        }

        char buff[BUFF_SIZE];
        int r = read(cfd, buff, BUFF_SIZE);
        if (r < 0) {
            perror("read");
            close(cfd);
            continue;
        }

        char *host = strstr(buff, "Host: ");
        if (host == NULL) {
            fprintf(stderr, "Invalid request\n");
            close(cfd);
            continue;
        }
        host += 6;
        char *end = strchr(host, '\n');
        if (end == NULL) {
            fprintf(stderr, "Invalid request\n");
            close(cfd);
            continue;
        }

        *end = '\0';
        struct hostent *he = gethostbyname(host);
        if (he == NULL) {
            fprintf(stderr, "Invalid hostname\n");
            close(cfd);
            continue;
        }

        struct sockaddr_in daddr;
        memset(&daddr, 0, sizeof(daddr));
        daddr.sin_family = AF_INET;
        daddr.sin_port = htons(80);
        daddr.sin_addr = *(struct in_addr *)he->h_addr;

        int dfd = socket(AF_INET, SOCK_STREAM, 0);
        if (dfd < 0) {
            perror("socket");
            close(cfd);
            continue;
        }

        int c = connect(dfd, (struct sockaddr *) &daddr, sizeof(daddr));
        if (c < 0) {
            perror("connect");
            close(cfd);
            close(dfd);
            continue;
        }

        write(dfd, buff, r);
        while (1) {
            r = read(dfd, buff, BUFF_SIZE);
            if (r <= 0)
                break;
            write(cfd, buff, r);
        }

        close(cfd);
        close(dfd);
    }

    close(sfd);
    return 0;
}