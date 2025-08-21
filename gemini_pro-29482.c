//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Error opening socket\n");
        return 1;
    }

    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    portno = 5000;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "Error binding socket to address\n");
        return 1;
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            fprintf(stderr, "Error accepting connection\n");
            return 1;
        }

        memset(buffer, 0, sizeof(buffer));
        recv(newsockfd, buffer, 255, 0);

        if (strcmp(buffer, "exit") == 0) {
            close(newsockfd);
            break;
        }

        printf("Received data: %s\n", buffer);

        memset(buffer, 0, sizeof(buffer));
        strcpy(buffer, "Hello world!");
        send(newsockfd, buffer, strlen(buffer), 0);

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}