//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, connfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s hostname\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        connfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&n);
        if (connfd == -1) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection from %s\n", inet_ntoa(cli_addr.sin_addr));

        char buffer[1024];
        int nbytes;

        while ((nbytes = recv(connfd, buffer, sizeof(buffer), 0)) > 0) {
            if (nbytes > 0)
                send(connfd, buffer, nbytes, 0);
        }

        printf("Connection closed\n");
        close(connfd);
    }

    close(sockfd);
    return 0;
}