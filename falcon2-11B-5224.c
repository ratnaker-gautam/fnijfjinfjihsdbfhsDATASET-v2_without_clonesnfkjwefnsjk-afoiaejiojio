//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: light-weight
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    portno = 8080; // Change to the port number you want to test

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        socklen_t clilen = sizeof(struct sockaddr_in);
        int newsockfd = accept(sockfd, (struct sockaddr *) &serv_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));

        bzero(buffer, 256);
        n = read(newsockfd, buffer, 256);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        printf("Received %d bytes from %s:%d\n", n, inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));

        bzero(buffer, 256);
        n = write(newsockfd, buffer, 256);
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        printf("Sent %d bytes to %s:%d\n", n, inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}