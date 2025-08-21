//MISTRAL-7B DATASET v1.0 Category: Stock market tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <time.h>
#define PORT 8080

struct stock {
    char symbol[10];
    float current_price;
    float highest_price;
    float lowest_price;
    float change_percent;
};

void print_stocks(struct stock stocks[], int num_stocks) {
    int i;
    for (i = 0; i < num_stocks; i++) {
        printf("%s: %.2f (%.2f%%) [%.2f, %.2f]\n", stocks[i].symbol, stocks[i].current_price, stocks[i].change_percent, stocks[i].lowest_price, stocks[i].highest_price);
    }
}

int main() {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    int n;
    char buffer[256];
    struct stock stocks[10];
    int num_stocks = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &clilen);
        bzero(buffer, 256);

        n = read(newsockfd, buffer, 255);
        buffer[n] = '\0';

        char symbol[10];
        sscanf(buffer, "%s %f %f %f %f", symbol, &stocks[num_stocks].current_price, &stocks[num_stocks].highest_price, &stocks[num_stocks].lowest_price, &stocks[num_stocks].change_percent);

        strcpy(stocks[num_stocks].symbol, symbol);

        num_stocks++;

        close(newsockfd);

        if (num_stocks >= 10) {
            print_stocks(stocks, num_stocks);
            num_stocks = 0;
            sleep(60);
        }
    }

    close(sockfd);

    return 0;
}