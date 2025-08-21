//MISTRAL-7B DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>

typedef struct {
    char method[8];
    char uri[256];
    int http_version;
} request_t;

typedef struct {
    int status_code;
    char status_message[128];
} response_t;

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int create_socket(int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        die("Can't create a socket");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        die("Can't bind to IP/port");

    if (listen(sockfd, 10) < 0)
        die("Can't listen");

    return sockfd;
}

int main() {
    int sockfd = create_socket(8080);
    int connfd;
    struct sockaddr_in client_addr;
    socklen_t client_size = sizeof(client_addr);

    printf("Surprised Simple Web Server started on port 8080!\n");

    while (true) {
        printf("Waiting for a request...\n");
        if ((connfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_size)) < 0)
            die("Problem with accepting connection");

        request_t req;
        response_t res;
        memset(&req, 0, sizeof(req));
        memset(&res, 0, sizeof(res));

        read(connfd, &req, sizeof(req));
        printf("Request received:\nMethod: %s\nURI: %s\nHTTP version: %d\n", req.method, req.uri, req.http_version);

        if (strcasecmp(req.method, "GET") != 0) {
            res.status_code = 405;
            strcpy(res.status_message, "Method Not Allowed");
        } else {
            if (strcmp(req.uri, "/") == 0) {
                res.status_code = 200;
                strcpy(res.status_message, "OK");
                const char html[] = "<html lang='en'>\n<head>\n<meta charset='UTF-8'>\n<title>Surprised Simple Web Server</title>\n</head>\n<body>\n<h1>Hello, World!</h1>\n</body>\n</html>";
                send(connfd, html, sizeof(html) - 1, 0);
            } else {
                res.status_code = 404;
                strcpy(res.status_message, "Not Found");
            }
        }

        write(connfd, &res, sizeof(res));
        close(connfd);
    }

    close(sockfd);
    return 0;
}