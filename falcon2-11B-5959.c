//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8888

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr, cli_addr;

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if ( bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0 ) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        if ( (n = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t *)&serv_addr)) < 0 ) {
            perror("ERROR on accept");
            exit(1);
        }
        printf("Client connected: %s\n", inet_ntoa(cli_addr.sin_addr));
        char buf[1024];
        bzero(buf, 1024);
        while (1) {
            if ( (n = recv(sockfd, buf, 1024, 0)) < 0 ) {
                perror("ERROR receiving data");
                break;
            }
            if ( n == 0 ) {
                printf("Client disconnected\n");
                break;
            }
            printf("Received: %s\n", buf);
            send(sockfd, buf, n, 0);
        }
        close(sockfd);
        break;
    }
    return 0;
}