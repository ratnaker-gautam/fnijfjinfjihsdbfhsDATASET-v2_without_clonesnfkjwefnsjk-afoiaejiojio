//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

int main() {
    int sockfd, portno, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("socket failed");
        return 1;
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        return 1;
    }

    if ( connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0 ) {
        perror("connect failed");
        return 1;
    }

    printf("Connected to FTP server\n");
    fflush(stdout);

    while (1) {
        bzero(buffer, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read failed");
            return 1;
        } else if (n == 0) {
            printf("Server closed the connection\n");
            break;
        }

        printf("%s", buffer);
        fflush(stdout);
    }

    close(sockfd);

    return 0;
}