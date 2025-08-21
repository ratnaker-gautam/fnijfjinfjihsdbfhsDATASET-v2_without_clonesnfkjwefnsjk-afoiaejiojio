//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments is provided
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <stock_symbol>\n", argv[0]);
        return 1;
    }

    // Open a TCP connection to the stock market database
    int sockfd;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        return 1;
    }

    // Query the stock market database for the given stock symbol
    char request[100];
    sprintf(request, "GET /api/v1/stocks/%s HTTP/1.1\r\n", argv[1]);
    send(sockfd, request, strlen(request), 0);

    // Receive the response from the stock market database
    char response[1000];
    memset(response, 0, sizeof(response));
    int n = recv(sockfd, response, sizeof(response), 0);
    if (n < 0) {
        perror("Error receiving response");
        return 1;
    }

    // Parse the response and extract the stock prices
    char *price;
    price = strstr(response, "\"price\": ");
    if (price == NULL) {
        fprintf(stderr, "Error parsing response\n");
        return 1;
    }
    price += 8; // Skip "\"price\": "
    price += 10; // Skip " "
    price += 5; // Skip ", "

    printf("Current stock price for %s: %s\n", argv[1], price);

    // Close the socket connection
    close(sockfd);

    return 0;
}