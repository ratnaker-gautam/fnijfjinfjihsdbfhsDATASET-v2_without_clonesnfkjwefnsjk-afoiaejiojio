//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        socklen_t client_len = sizeof(serv_addr);
        int newsockfd = accept(sockfd, (struct sockaddr*)&serv_addr, &client_len);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        bzero(buffer, sizeof(buffer));

        n = recv(newsockfd, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received data: %s\n", buffer);

        send(newsockfd, buffer, n, 0);
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}