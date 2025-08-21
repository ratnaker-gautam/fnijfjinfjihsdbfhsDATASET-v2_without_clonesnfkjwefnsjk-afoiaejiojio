//Gemma-7B DATASET v1.0 Category: Email Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_MSG_LEN 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char msg_buf[MAX_MSG_LEN];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(65535);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    while (1) {
        int len = read(newsockfd, msg_buf, MAX_MSG_LEN);
        if (len > 0) {
            write(newsockfd, msg_buf, len);
        } else if (len < 0) {
            perror("Error reading message");
            exit(1);
        } else if (len == 0) {
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}