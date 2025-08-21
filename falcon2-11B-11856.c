//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: authentic
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT 80
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[BUFSIZE];

    if (argc!= 2) {
        printf("Usage: %s <target>\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error in creating socket\n");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    bzero(&(serv_addr.sin_addr), sizeof(serv_addr.sin_addr));

    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        printf("Invalid address\n");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection failed\n");
        return 1;
    }

    printf("Connected to %s:%d\n", argv[1], PORT);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        n = write(sockfd, "GET / HTTP/1.1\r\n", 27);
        if (n < 0) {
            printf("Error in writing to socket\n");
            return 1;
        }

        memset(buffer, 0, sizeof(buffer));
        n = read(sockfd, buffer, BUFSIZE);
        if (n < 0) {
            printf("Error in reading from socket\n");
            return 1;
        }

        if (strcmp(buffer, "HTTP/1.1 200 OK") == 0) {
            printf("Port %d is open\n", PORT);
            break;
        }
    }

    close(sockfd);
    return 0;
}