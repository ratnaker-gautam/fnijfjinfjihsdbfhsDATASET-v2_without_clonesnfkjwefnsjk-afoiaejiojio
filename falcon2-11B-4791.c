//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serveraddr, cliaddr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        cliaddr.sin_family = AF_INET;
        cliaddr.sin_port = htons(0);
        cliaddr.sin_addr.s_addr = INADDR_ANY;

        if ((portno = accept(sockfd, (struct sockaddr *)&cliaddr, (socklen_t*)&n)) < 0) {
            perror("accept failed");
            exit(1);
        }

        char buf[1024];
        read(portno, buf, 1024);

        int cli_sock = accept(sockfd, (struct sockaddr *)&cliaddr, (socklen_t*)&n);
        int conn_sock = accept(sockfd, (struct sockaddr *)&cliaddr, (socklen_t*)&n);

        write(cli_sock, buf, strlen(buf));
        close(cli_sock);

        read(conn_sock, buf, 1024);
        write(portno, buf, strlen(buf));
        close(conn_sock);
    }

    close(sockfd);
    return 0;
}