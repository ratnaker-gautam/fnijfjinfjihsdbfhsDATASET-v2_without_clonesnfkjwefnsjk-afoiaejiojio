//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

char *method = "GET";
char *host = "www.example.com";
char *path = "/";
char *version = "HTTP/1.1";
char *connection = "close";

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    int len;
    char buffer[2048];
    char *ptr;
    char *header = NULL;
    char *body = NULL;
    int bodylen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    inet_pton(AF_INET, host, &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    sprintf(buffer, "%s %s HTTP/1.1\r\nHost: %s\r\nConnection: %s\r\nUser-Agent: Ken Thompson's HTTP Client\r\n\r\n",
            method, path, host, connection);

    write(sockfd, buffer, strlen(buffer));

    while ((len = read(sockfd, buffer, sizeof(buffer))) > 0) {
        buffer[len] = '\0';
        header = strstr(buffer, "\r\n\r\n");
        if (header!= NULL) {
            *header = '\0';
            body = strdup(header + 4);
            bodylen = strlen(body);
            printf("HTTP/1.1 %s\r\nContent-Length: %d\r\n\r\n%s",
                   (header - 9), bodylen, body);
            free(body);
            break;
        }
    }

    close(sockfd);

    return 0;
}