//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main() {
    int sockfd, valread, n, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    portno = 0;

    while (1) {
        sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        if (sockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        n = read(sockfd, &portno, sizeof(portno));

        if (n < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        close(sockfd);

        if (portno == 0) {
            continue;
        }

        if (inet_aton("127.0.0.1", &serv_addr.sin_addr) == 0) {
            fprintf(stderr, "inet_aton failed\n");
            exit(EXIT_FAILURE);
        }

        if (inet_aton("127.0.0.1", &cli_addr.sin_addr) == 0) {
            fprintf(stderr, "inet_aton failed\n");
            exit(EXIT_FAILURE);
        }

        if (connect(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr)) < 0) {
            perror("connect failed");
            exit(EXIT_FAILURE);
        }

        send(sockfd, "Hello, I am Server", 24, 0);

        close(sockfd);
    }

    return 0;
}