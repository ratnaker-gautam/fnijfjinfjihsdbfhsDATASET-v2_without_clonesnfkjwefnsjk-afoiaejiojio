//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PACKET_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[MAX_PACKET_SIZE];
    int addrlen;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <server IP address>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(80); // Default port for HTTP
    if (inet_aton(argv[1], &serveraddr.sin_addr) == 0) {
        fprintf(stderr, "Invalid IP address\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("connect");
        exit(1);
    }

    while (1) {
        n = read(sockfd, buffer, MAX_PACKET_SIZE);
        if (n <= 0) {
            if (n == 0)
                printf("Connection closed\n");
            else
                perror("read");
            exit(1);
        }

        if (strstr(buffer, "GET /")!= NULL) {
            struct hostent *host;
            struct in_addr *ip;
            char ipstr[INET_ADDRSTRLEN];

            host = gethostbyname(argv[1]);
            if (host == NULL) {
                fprintf(stderr, "Invalid server IP address\n");
                exit(1);
            }

            ip = (struct in_addr *)host->h_addr_list[0];
            inet_ntop(AF_INET, &ip->s_addr, ipstr, INET_ADDRSTRLEN);
            if (strstr(ipstr, "127.0.0.1")!= NULL) {
                printf("Blocked IP address %s\n", ipstr);
                exit(0);
            }
        }

        write(sockfd, buffer, n);
    }

    return 0;
}