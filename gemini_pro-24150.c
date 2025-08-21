//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_URLS 100
#define MAX_URL_LEN 256
#define MAX_RESP_LEN 1024
#define DEFAULT_PORT 80
#define DEFAULT_TIMEOUT 10

typedef struct url_t {
    char *url;
    int port;
    int timeout;
} url_t;

typedef struct result_t {
    url_t *url;
    int status;
    char *resp;
} result_t;

int main(int argc, char **argv) {
    int opt;
    int num_urls = 0;
    url_t urls[MAX_URLS];
    result_t results[MAX_URLS];
    int sockfd;
    struct sockaddr_in servaddr;
    char req[MAX_URL_LEN + 32];
    char resp[MAX_RESP_LEN];
    int n;
    struct timeval tv;
    fd_set readfds;
    int maxfd = 0;

    while ((opt = getopt(argc, argv, "u:p:t:")) != -1) {
        switch (opt) {
            case 'u':
                if (num_urls >= MAX_URLS) {
                    fprintf(stderr, "Error: too many URLs specified\n");
                    exit(1);
                }
                urls[num_urls].url = strdup(optarg);
                urls[num_urls].port = DEFAULT_PORT;
                urls[num_urls].timeout = DEFAULT_TIMEOUT;
                num_urls++;
                break;
            case 'p':
                urls[num_urls - 1].port = atoi(optarg);
                break;
            case 't':
                urls[num_urls - 1].timeout = atoi(optarg);
                break;
            default:
                fprintf(stderr, "Usage: %s -u <URL> [-p <port>] [-t <timeout>]\n", argv[0]);
                exit(1);
        }
    }

    if (num_urls == 0) {
        fprintf(stderr, "Error: no URLs specified\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(DEFAULT_PORT);

    for (int i = 0; i < num_urls; i++) {
        if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
            perror("connect");
            results[i].status = -1;
            results[i].resp = NULL;
            continue;
        }

        sprintf(req, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", urls[i].url);

        if (send(sockfd, req, strlen(req), 0) == -1) {
            perror("send");
            results[i].status = -1;
            results[i].resp = NULL;
            continue;
        }

        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        maxfd = sockfd;

        tv.tv_sec = urls[i].timeout;
        tv.tv_usec = 0;

        if (select(maxfd + 1, &readfds, NULL, NULL, &tv) == -1) {
            perror("select");
            results[i].status = -1;
            results[i].resp = NULL;
            continue;
        }

        if (!FD_ISSET(sockfd, &readfds)) {
            fprintf(stderr, "Error: timeout\n");
            results[i].status = -1;
            results[i].resp = NULL;
            continue;
        }

        n = recv(sockfd, resp, MAX_RESP_LEN, 0);
        if (n == -1) {
            perror("recv");
            results[i].status = -1;
            results[i].resp = NULL;
            continue;
        }

        results[i].status = 200;
        results[i].resp = malloc(n + 1);
        memcpy(results[i].resp, resp, n);
        results[i].resp[n] = '\0';
    }

    close(sockfd);

    for (int i = 0; i < num_urls; i++) {
        if (results[i].status == -1) {
            printf("%s: DOWN\n", urls[i].url);
        } else {
            printf("%s: UP (HTTP status code: %d)\n", urls[i].url, results[i].status);
        }
    }

    return 0;
}