//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: ultraprecise
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

#define PORT 80

int main()
{
    int sockfd, new_sockfd, n, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    while (1) {
        if ((new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &len)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        if (strncmp(buf, "GET /index.html HTTP/1.1\r\nHost: example.com\r\n\r\n", 65) == 0) {
            printf("Request from: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
            printf("Request: GET /index.html HTTP/1.1\r\nHost: example.com\r\n\r\n");
            printf("Sending response...\n");
        } else {
            printf("Malicious activity detected! Closing connection...\n");
            close(new_sockfd);
        }

        shutdown(new_sockfd, 2);
        close(new_sockfd);
    }

    return 0;
}