//Falcon2-11B DATASET v1.0 Category: Wireless Network Scanner ; Style: shocked
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <network IP>\n", argv[0]);
        return 1;
    }

    struct hostent *host;
    struct sockaddr_in serv_addr;

    char ip[INET_ADDRSTRLEN];

    host = gethostbyname(argv[1]);
    if (host == NULL) {
        printf("Host not found\n");
        return 1;
    }

    printf("Scanning network %s...\n", argv[1]);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bzero((char *)&serv_addr.sin_addr, sizeof(serv_addr.sin_addr));
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(12345);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return 1;
    }

    if (send(sockfd, "Hello, world!", 13, 0) < 0) {
        perror("send");
        return 1;
    }

    if (recv(sockfd, ip, INET_ADDRSTRLEN, 0) < 0) {
        perror("recv");
        return 1;
    }

    printf("IP address of the server: %s\n", ip);

    close(sockfd);

    return 0;
}