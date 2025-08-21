//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define HTTP_PORT 80

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(HTTP_PORT);
    addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    char *request = "GET / HTTP/1.1\r\nHost: %s\r\n\r\n";
    char *host = argv[1];
    char buffer[4096];

    int n = snprintf(buffer, sizeof(buffer), request, host);
    if (n < 0) {
        perror("snprintf");
        return EXIT_FAILURE;
    }

    if (send(sockfd, buffer, n, 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    while (1) {
        n = recv(sockfd, buffer, sizeof(buffer), 0);
        if (n == -1) {
            perror("recv");
            return EXIT_FAILURE;
        } else if (n == 0) {
            break;
        }

        fwrite(buffer, n, 1, stdout);
    }

    close(sockfd);

    return EXIT_SUCCESS;
}