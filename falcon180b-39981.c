//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BACKLOG 5

int main() {
    int sockfd, newsockfd, addrlen, opt = 1;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1025];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    listen(sockfd, BACKLOG);

    addrlen = sizeof(cli_addr);

    while(1) {
        newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &addrlen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);
        recv(newsockfd, buffer, 1024, 0);

        printf("Client message: %s\n", buffer);

        close(newsockfd);
    }

    return 0;
}