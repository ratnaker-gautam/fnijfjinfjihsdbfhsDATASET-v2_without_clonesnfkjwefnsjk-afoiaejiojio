//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        exit(1);
    }

    portno = 110;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address/address not supported\n");
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Connected to POP3 server\n");
    printf("Enter command: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (strstr(buffer, "USER")!= NULL) {
        n = write(sockfd, "user\r\n", 7);
        if (n < 0) {
            perror("ERROR writing");
            exit(1);
        }
    }

    if (strstr(buffer, "PASS")!= NULL) {
        n = write(sockfd, "password\r\n", 12);
        if (n < 0) {
            perror("ERROR writing");
            exit(1);
        }
    }

    if (strstr(buffer, "TOP")!= NULL) {
        n = write(sockfd, "1\r\n", 3);
        if (n < 0) {
            perror("ERROR writing");
            exit(1);
        }
    }

    if (strstr(buffer, "RETR")!= NULL) {
        n = write(sockfd, "1\r\n", 3);
        if (n < 0) {
            perror("ERROR writing");
            exit(1);
        }

        if (read(sockfd, buffer, 1024) < 0) {
            perror("ERROR reading");
            exit(1);
        }

        printf("%s", buffer);
    }

    if (strstr(buffer, "QUIT")!= NULL) {
        n = write(sockfd, "quit\r\n", 7);
        if (n < 0) {
            perror("ERROR writing");
            exit(1);
        }
    }

    close(sockfd);
    return 0;
}