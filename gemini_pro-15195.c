//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFF_SIZE 1024

typedef enum {false, true} bool;

struct http_request {
    char *method;
    char *path;
    char *version;
};

struct http_response {
    int code;
    char *content;
};

void send_http_response(int sockfd, struct http_response response) {
    char buffer[BUFF_SIZE];

    sprintf(buffer, "HTTP/1.1 %d %s\r\n", response.code, "OK");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "Content-Type: text/html\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "Content-Length: %d\r\n", strlen(response.content));
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    send(sockfd, response.content, strlen(response.content), 0);
}

bool parse_http_request(char *request, struct http_request *r) {
    char *line, *ptr, *token;

    line = strdup(request);
    ptr = line;

    token = strtok(ptr, " ");
    if (!token) return false;
    r->method = strdup(token);

    token = strtok(NULL, " ");
    if (!token) return false;
    r->path = strdup(token);

    token = strtok(NULL, " ");
    if (!token) return false;
    r->version = strdup(token);

    free(line);
    return true;
}

struct http_response handle_request(struct http_request request) {
    struct http_response response;

    response.code = 200;
    response.content = malloc(BUFF_SIZE);

    if (!strcmp(request.method, "GET")) {
        if (!strcmp(request.path, "/")) {
            sprintf(response.content, "<h1>Welcome to the web server!</h1>");
        } else {
            sprintf(response.content, "<h1>Error 404: Page Not Found</h1>");
            response.code = 404;
        }
    } else {
        sprintf(response.content, "<h1>Method Not Allowed</h1>");
        response.code = 405;
    }

    return response;
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFF_SIZE];
    struct http_request request;
    struct http_response response;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        memset(buffer, 0, BUFF_SIZE);
        read(newsockfd, buffer, BUFF_SIZE - 1);

        if (!parse_http_request(buffer, &request)) {
            response.code = 400;
            sprintf(response.content, "<h1>Bad Request</h1>");
        } else {
            response = handle_request(request);
        }

        send_http_response(newsockfd, response);

        close(newsockfd);
    }

    return 0;
}