//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX 100
#define PORT 5000
#define SA struct sockaddr

int main() {
    int sockfd, newsockfd, portno, clilen, i, sd, val, max_sd = 0;
    char buffer[1024];
    struct sockaddr_in serv_addr, cli_addr;
    char *message = "QoS Monitor";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    printf("Server is listening on port %d\n", PORT);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        if (sd == 0 || cli_addr.sin_port > sd) {
            sd = cli_addr.sin_port;
        }

        printf("New connection with port %d\n", ntohs(cli_addr.sin_port));
        send(newsockfd, message, strlen(message), 0);
        close(newsockfd);
    }

    return 0;
}