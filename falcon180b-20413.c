//Falcon-180B DATASET v1.0 Category: Networking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 100
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd, newsockfd, clilen, len;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0) {
        error("ERROR opening socket");
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR on binding");
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&clilen);
        if (newsockfd < 0) {
            error("ERROR on accept");
        }

        puts("New connection");
        send(newsockfd, "Connected to the server", strlen("Connected to the server"), 0);

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            len = recv(newsockfd, buffer, MAX, 0);
            if (len <= 0) {
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                send(newsockfd, "Connection closed", strlen("Connection closed"), 0);
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}