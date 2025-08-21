//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(12345);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    portno = accept(sockfd, (struct sockaddr *)&serv_addr, (socklen_t*)&n);

    if (portno < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    char buf[256];

    bzero(buf, 256);

    while ((n = recv(portno, buf, 255, 0)) > 0) {
        printf("Received %s\n", buf);
        bzero(buf, 256);
        n = send(portno, buf, 255, 0);
        if (n < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
    }

    close(portno);

    return 0;
}