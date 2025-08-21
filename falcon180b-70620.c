//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_REQUEST_LEN 4096
#define MAX_RESPONSE_LEN 4096
#define CRLF "\r\n"
#define HTTP_VERSION "HTTP/1.1"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *host = "localhost";
    char *port = "8080";
    char *request_file = "index.html";
    char request[MAX_REQUEST_LEN];
    char response[MAX_RESPONSE_LEN];
    int ret;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(port));
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        perror("connect");
        exit(1);
    }

    snprintf(request, MAX_REQUEST_LEN,
            "GET /%s HTTP/1.1" CRLF
            "Host: %s:%s" CRLF
            "Connection: close" CRLF
            "Accept: */*" CRLF
            "User-Agent: Mozilla/5.0 (Windows NT 6.1; WOW64; rv:25.0) Gecko/20100101 Firefox/25.0" CRLF
            "Accept-Encoding: gzip, deflate" CRLF
            "Accept-Language: en-US,en;q=0.5" CRLF
            "Cookie: foo=bar" CRLF
            "" CRLF,
            request_file);

    ret = send(sockfd, request, strlen(request), 0);
    if (ret == -1) {
        perror("send");
        exit(1);
    }

    memset(response, 0, MAX_RESPONSE_LEN);
    ret = recv(sockfd, response, MAX_RESPONSE_LEN, 0);
    if (ret == -1) {
        perror("recv");
        exit(1);
    }

    printf("Response:\n%s\n", response);

    close(sockfd);
    return 0;
}