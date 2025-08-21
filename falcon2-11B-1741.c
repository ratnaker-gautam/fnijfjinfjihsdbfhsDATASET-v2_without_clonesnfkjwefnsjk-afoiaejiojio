//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    while (1) {
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = INADDR_ANY;
        cli_addr.sin_port = htons(portno);

        n = sizeof(serv_addr);
        if (connect(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr)) < 0) {
            perror("connect failed");
            exit(EXIT_FAILURE);
        }

        printf("Connected by %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        char buf[256];
        bzero(buf, 256);
        n = read(sockfd, buf, 255);
        if (n < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }
        printf("Received: %s\n", buf);

        write(sockfd, "HTTP/1.1 200 OK\r\n\r\n", 24);

        bzero(buf, 256);
        strcpy(buf, "Hello, World!");
        n = write(sockfd, buf, 13);
        if (n < 0) {
            perror("write failed");
            exit(EXIT_FAILURE);
        }
        printf("Sent: %s\n", buf);

        close(sockfd);
        break;
    }

    close(sockfd);
    return 0;
}