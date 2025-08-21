//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: Cryptic
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main() {
    struct sockaddr_in sa, ca;
    int sfd, cfd, len;

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(80);
    sa.sin_addr.s_addr = INADDR_ANY;

    if (bind(sfd, (struct sockaddr *)&sa, sizeof(sa)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sfd, 10) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        cfd = accept(sfd, (struct sockaddr *)&ca, &len);
        if (cfd == -1) {
            perror("accept");
            continue;
        }

        char buf[1024];
        while ((len = recv(cfd, buf, sizeof(buf), 0)) > 0) {
            char *p = buf;
            while (len--) {
                *p++ ^= 0x55;
            }
            if (send(cfd, buf, len, 0) == -1) {
                perror("send");
                break;
            }
        }

        if (len == -1) {
            perror("recv");
            close(cfd);
        }
    }

    close(sfd);
    return 0;
}