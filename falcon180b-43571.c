//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_HOST_NAME 256
#define MAX_DATA_SIZE 1024

int main(int argc, char *argv[])
{
    int sockfd, numbytes;
    char senddata[MAX_DATA_SIZE];
    char recvdata[MAX_DATA_SIZE];
    struct hostent *he;
    struct sockaddr_in servaddr;

    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <host> <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    strncpy(senddata, "PING", MAX_DATA_SIZE);
    senddata[4] = '\0';

    if ((he = gethostbyname(argv[1])) == NULL) {
        fprintf(stderr, "gethostbyname() error\n");
        exit(EXIT_FAILURE);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    bcopy(he->h_addr, &servaddr.sin_addr, he->h_length);
    servaddr.sin_port = htons(atoi(argv[2]));

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        fprintf(stderr, "socket() error\n");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        fprintf(stderr, "connect() error\n");
        exit(EXIT_FAILURE);
    }

    numbytes = send(sockfd, senddata, strlen(senddata), 0);
    if (numbytes < 0) {
        fprintf(stderr, "send() error\n");
        exit(EXIT_FAILURE);
    }

    numbytes = recv(sockfd, recvdata, MAX_DATA_SIZE, 0);
    if (numbytes < 0) {
        fprintf(stderr, "recv() error\n");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", recvdata);

    close(sockfd);
    return 0;
}