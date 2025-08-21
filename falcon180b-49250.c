//Falcon-180B DATASET v1.0 Category: Firewall ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024
#define PORT 8080
#define IP_ADDRESS "127.0.0.1"

void log_packet(char *packet) {
    printf("Packet: %s\n", packet);
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    socklen_t clilen;
    char *message;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("accept failed");
            exit(1);
        }

        message = inet_ntoa(cli_addr.sin_addr);
        printf("Connection from: %s\n", message);

        while (1) {
            memset(buffer, 0, BUF_SIZE);
            if (recv(newsockfd, buffer, BUF_SIZE, 0) <= 0) {
                break;
            }

            log_packet(buffer);

            if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
                perror("send failed");
                exit(1);
            }
        }

        close(newsockfd);
    }

    return 0;
}