//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: synchronous
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<netdb.h>
#include<string.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    char send_buf[256];
    char recv_buf[256];
    char *hostname = "www.google.com";
    int opt = 1;
    int yes = 1;
    int timeout = 3;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(hostname);
    serv_addr.sin_port = htons(80);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("ERROR setting SO_REUSEADDR option");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("ERROR setting SO_REUSEPORT option");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_KEEPALIVE, &opt, sizeof(opt))) {
        perror("ERROR setting SO_KEEPALIVE option");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_LINGER, &opt, sizeof(opt))) {
        perror("ERROR setting SO_LINGER option");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout))) {
        perror("ERROR setting SO_RCVTIMEO option");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout))) {
        perror("ERROR setting SO_SNDTIMEO option");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Enter the URL: ");
    fgets(send_buf, 256, stdin);
    send(sockfd, send_buf, strlen(send_buf), 0);

    recv(sockfd, recv_buf, 256, 0);
    printf("Internet Speed is %s\n", recv_buf);

    close(sockfd);
    return 0;
}