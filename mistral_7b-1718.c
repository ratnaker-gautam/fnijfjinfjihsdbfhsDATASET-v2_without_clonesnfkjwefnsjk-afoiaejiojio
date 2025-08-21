//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_BUFFER 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int create_socket(int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        die("ERROR opening socket");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        die("ERROR connecting");

    return sockfd;
}

int send_request(int sockfd, const char *host, const char *path) {
    char request[MAX_BUFFER];
    int len;

    snprintf(request, MAX_BUFFER,
             "GET %s HTTP/1.1\r\n"
             "Host: %s\r\n"
             "User-Agent: MyHTTPClient/1.0\r\n"
             "Accept: */*\r\n"
             "Connection: close\r\n\r\n");

    len = sprintf(request, request, path, host);

    if (send(sockfd, request, len, 0) < 0)
        die("ERROR sending request");
}

int main(int argc, char **argv) {
    int sockfd;
    char *host, *path;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <host> <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    host = argv[1];
    path = argv[2];

    sockfd = create_socket(80);
    send_request(sockfd, host, path);

    char buffer[MAX_BUFFER];
    ssize_t n;
    int status_code;

    while ((n = recv(sockfd, buffer, MAX_BUFFER, 0)) > 0) {
        printf("%s", buffer, n);
        fflush(stdout);

        if (sscanf(buffer, "%d %*s", &status_code) == 1) {
            break;
        }
    }

    close(sockfd);
    return EXIT_SUCCESS;
}