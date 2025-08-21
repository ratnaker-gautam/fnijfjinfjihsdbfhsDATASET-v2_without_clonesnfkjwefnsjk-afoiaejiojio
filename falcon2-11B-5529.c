//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

#define MAX_QUERY_COUNT 5
#define MAX_QUERY_LEN 256

int main(int argc, char *argv[]) {
    int sockfd, portno;
    struct addrinfo hints, *servinfo, *p;
    int rv;
    struct sockaddr_in serv_addr;
    char buffer[MAX_QUERY_LEN];
    char query_str[MAX_QUERY_LEN];
    char response_str[MAX_QUERY_LEN];
    int query_count = 0;

    memset(&servinfo, 0, sizeof(servinfo));
    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if ((rv = getaddrinfo(NULL, "www.google.com", &hints, &servinfo))!= 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));
        return 1;
    }

    for (p = servinfo; p!= NULL; p = p->ai_next) {
        if ((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1) {
            perror("socket");
            continue;
        }

        if (connect(sockfd, p->ai_addr, p->ai_addrlen) == -1) {
            perror("connect");
            close(sockfd);
            continue;
        }

        if (query_count++ < MAX_QUERY_COUNT) {
            sprintf(query_str, "GET / HTTP/1.1\r\nHost: www.google.com\r\n\r\n");
            write(sockfd, query_str, strlen(query_str));

            if (read(sockfd, buffer, MAX_QUERY_LEN) > 0) {
                if (strstr(buffer, "200 OK")!= NULL) {
                    printf("Response: %s\n", buffer);
                }
            }
        }

        close(sockfd);
    }

    freeaddrinfo(servinfo);

    return 0;
}