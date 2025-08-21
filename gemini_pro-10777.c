//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: Cryptic
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

struct data {
    char type[16];
    char value[64];
};

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    time_t ticks;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }

        bzero(buffer, 256);
        read(newsockfd, buffer, 255);

        struct data *d = (struct data *) buffer;

        if (!strcmp(d->type, "temp")) {
            ticks = time(NULL);
            snprintf(d->value, sizeof(d->value), "%ld", ticks);
        } else if (!strcmp(d->type, "light")) {
            strcpy(d->value, "on");
        } else if (!strcmp(d->type, "door")) {
            strcpy(d->value, "open");
        }

        write(newsockfd, buffer, sizeof(struct data));
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}