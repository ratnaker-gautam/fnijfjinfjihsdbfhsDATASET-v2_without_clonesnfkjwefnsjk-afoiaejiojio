//Falcon2-11B DATASET v1.0 Category: Networking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    if (argc < 2) {
        fprintf(stderr, "usage %s hostname\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        portno = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (portno < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connected by %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            bzero(buffer, 256);
            clilen = read(portno, buffer, 256);
            if (clilen < 0) {
                perror("read");
                exit(1);
            }

            if (clilen == 0) {
                break;
            }

            printf("Received: %s\n", buffer);

            bzero(buffer, 256);
            write(portno, buffer, 256);
        }

        close(portno);
    }

    close(sockfd);
    return 0;
}