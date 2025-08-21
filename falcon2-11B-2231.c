//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

#define PORT 80

void handle_sigalrm(int sig) {
    printf("SIGALRM!\n");
}

int main(int argc, char *argv[]) {
    signal(SIGALRM, handle_sigalrm);

    struct timeval tv;
    tv.tv_sec = 1;
    tv.tv_usec = 0;

    alarm(1);

    char url[1024];
    snprintf(url, sizeof(url), "http://%s:%s", argv[1], PORT);

    char *result = NULL;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    printf("Connecting to %s...\n", url);
    if (send(sockfd, url, strlen(url), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, &result, 1024, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", result);
    alarm(0);
    return 0;
}