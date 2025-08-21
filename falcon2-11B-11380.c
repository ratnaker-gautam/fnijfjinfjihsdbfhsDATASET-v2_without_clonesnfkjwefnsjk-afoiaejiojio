//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, clilen, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1000];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    while (1) {
        clilen = sizeof(cli_addr);
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = 0;
        cli_addr.sin_port = htons(portno);
        if ((clilen = connect(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr))) < 0) {
            perror("connection failed");
            exit(EXIT_FAILURE);
        }
        printf("Connected by client\n");
        for (i = 0; i < 1000; i++) {
            if (read(sockfd, buffer, 1000) < 0) {
                perror("read failed");
                exit(EXIT_FAILURE);
            }
            printf("Client: %s", buffer);
        }
        printf("\n");
        if (write(sockfd, "Hello, client", 14) < 0) {
            perror("write failed");
            exit(EXIT_FAILURE);
        }
        printf("Sent message\n");
        close(sockfd);
        break;
    }

    return 0;
}