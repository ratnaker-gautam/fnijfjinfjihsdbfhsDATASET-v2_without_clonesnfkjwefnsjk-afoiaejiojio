//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

void error_handling(const char* message);

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        error_handling("Error opening socket");
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("Error binding socket");
    }

    listen(sockfd, 5);

    while (1) {
        if ((newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, (socklen_t*)&addrlen)) < 0) {
            error_handling("Error accepting connection");
        }

        send(newsockfd, "Welcome to the Medieval Kingdom of Socket Programming!\n", 61, 0);

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}

void error_handling(const char* message) {
    perror(message);
    exit(1);
}