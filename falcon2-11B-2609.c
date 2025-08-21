//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int sockfd, portno, newsockfd, nbytes;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &nbytes);
        if (newsockfd < 0) {
            perror("ERROR on accepting");
            exit(1);
        }

        printf("Connected by client with address: %s\n", inet_ntoa(cli_addr.sin_addr));

        nbytes = read(newsockfd, buf, 256);
        if (nbytes < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        buf[nbytes] = '\0';

        printf("Received: %s\n", buf);

        nbytes = write(newsockfd, buf, strlen(buf));
        if (nbytes < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}