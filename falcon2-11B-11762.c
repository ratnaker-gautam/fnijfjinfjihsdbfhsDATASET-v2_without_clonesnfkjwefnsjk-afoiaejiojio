//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        if ((portno = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&n)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        if ((n = recv(portno, buf, 1024, 0)) < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        printf("%s", buf);

        if (send(portno, buf, n, 0) < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        close(portno);
    }

    return 0;
}