//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 512

void print_error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    struct sockaddr_in address;
    int sockfd, n, portno;
    char buffer[MAXLINE];

    if (argc < 2) {
        fprintf(stderr, "usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        print_error("ERROR opening socket");

    portno = PORT;
    address.sin_family = AF_INET;
    address.sin_port = htons(portno);
    address.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
        print_error("ERROR connecting");

    while (1) {
        n = read(sockfd, buffer, MAXLINE);
        if (n < 0)
            print_error("ERROR reading from socket");
        else if (n == 0)
            break;
        else
            printf("%s", buffer);
    }

    close(sockfd);

    return 0;
}