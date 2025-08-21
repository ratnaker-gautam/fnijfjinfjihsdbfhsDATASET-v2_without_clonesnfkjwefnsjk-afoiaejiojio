//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_NUMBER 50000
#define SERVER_ADDRESS "127.0.0.1"

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    int sockfd, port, n;
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT_NUMBER);
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("ERROR connecting");
        return 1;
    }

    if (send(sockfd, "GET / HTTP/1.1\r\nHost: " SERVER_ADDRESS "\r\n\r\n", 64, 0) < 0) {
        perror("ERROR sending data");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT_NUMBER);
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) >= 0) {
        printf("Port %d is open\n", PORT_NUMBER);
    } else {
        printf("Port %d is closed\n", PORT_NUMBER);
    }

    close(sockfd);
    return 0;
}