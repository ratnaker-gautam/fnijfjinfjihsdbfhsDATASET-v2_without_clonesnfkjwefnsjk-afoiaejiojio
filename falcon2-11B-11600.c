//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    portno = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &n);
    if (portno < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Connected by %s\n", inet_ntoa(serv_addr.sin_addr));

    n = read(portno, &n, sizeof(n));
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    printf("Received %d bytes\n", n);

    n = write(portno, "Hello, world!", 13);
    if (n < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    printf("Sent %d bytes\n", n);

    close(portno);
    return 0;
}