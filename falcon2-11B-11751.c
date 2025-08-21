//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define SERVER_HOST "imap.example.com"
#define SERVER_PORT 143

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];
    char msg[100];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    servaddr.sin_addr.s_addr = inet_addr(SERVER_HOST);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Connected to IMAP server.\n");
    printf("Enter command: ");
    fgets(msg, sizeof(msg), stdin);

    bzero(buf, sizeof(buf));
    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        perror("ERROR sending command");
        exit(1);
    }

    bzero(buf, sizeof(buf));
    if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
        perror("ERROR receiving response");
        exit(1);
    }

    printf("Response from server: %s\n", buf);

    close(sockfd);

    return 0;
}