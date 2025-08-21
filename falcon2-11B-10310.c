//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: visionary
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    portno = 8080; // choose a port for your server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        return 1;
    }

    listen(sockfd, 5); // backlog of 5 connections

    for (;;) {
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            continue;
        }

        char buffer[1024];
        int n = read(newsockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            close(newsockfd);
            continue;
        }

        printf("Received: %s\n", buffer);
        write(newsockfd, buffer, n);
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}