//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

// #define DEBUG 1

#ifdef DEBUG
#define dbgprintf(...) printf(__VA_ARGS__)
#else
#define dbgprintf(...)
#endif

struct proxy_config {
    int port;
    char *host;
};

struct proxy_request {
    char *method;
    char *path;
    char *version;
    char *headers;
    char *body;
};

int create_socket(int port) {
    int sockfd;
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

int accept_connection(int sockfd) {
    int connfd;
    struct sockaddr_in cliaddr;
    socklen_t len;

    len = sizeof(cliaddr);
    connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (connfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    return connfd;
}

struct proxy_request *parse_request(char *request) {
    struct proxy_request *req;
    char *line, *tmp;
    int i;

    req = malloc(sizeof(struct proxy_request));
    if (req == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    line = strtok(request, "\r\n");
    tmp = strtok(line, " ");
    req->method = strdup(tmp);
    tmp = strtok(NULL, " ");
    req->path = strdup(tmp);
    tmp = strtok(NULL, " ");
    req->version = strdup(tmp);

    req->headers = strdup("");
    i = 0;
    while ((line = strtok(NULL, "\r\n")) != NULL) {
        if (strcmp(line, "") == 0) {
            break;
        }
        if (i > 0) {
            strcat(req->headers, "\r\n");
        }
        strcat(req->headers, line);
        i++;
    }

    if ((line = strtok(NULL, "\r\n")) != NULL) {
        req->body = strdup(line);
    } else {
        req->body = strdup("");
    }

    return req;
}

void free_request(struct proxy_request *req) {
    free(req->method);
    free(req->path);
    free(req->version);
    free(req->headers);
    free(req->body);
    free(req);
}

void forward_request(struct proxy_request *req, struct proxy_config *config) {
    int sockfd;
    struct hostent *host;
    struct sockaddr_in servaddr;
    char *request;

    host = gethostbyname(config->host);
    if (host == NULL) {
        perror("gethostbyname");
        exit(EXIT_FAILURE);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(config->port);
    memcpy(&servaddr.sin_addr, host->h_addr, host->h_length);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    request = malloc(strlen(req->method) + strlen(req->path) + strlen(req->version) + strlen(req->headers) + strlen(req->body) + 10);
    if (request == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    sprintf(request, "%s %s %s\r\n%s\r\n%s", req->method, req->path, req->version, req->headers, req->body);

    dbgprintf("Forwarding request:\n%s", request);

    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    free(request);
    close(sockfd);
}

void handle_connection(int connfd) {
    char request[4096];
    struct proxy_request *req;
    struct proxy_config config;

    config.port = 80;
    config.host = "www.example.com";

    if (recv(connfd, request, sizeof(request), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    req = parse_request(request);

    forward_request(req, &config);

    free_request(req);
    close(connfd);
}

int main(int argc, char *argv[]) {
    int sockfd;

    sockfd = create_socket(1234);

    while (1) {
        int connfd;

        connfd = accept_connection(sockfd);
        handle_connection(connfd);
    }

    close(sockfd);

    return 0;
}