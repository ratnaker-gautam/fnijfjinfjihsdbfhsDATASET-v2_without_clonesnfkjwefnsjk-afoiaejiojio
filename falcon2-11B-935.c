//Falcon2-11B DATASET v1.0 Category: Wireless Network Scanner ; Style: creative
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return 1;
    }

    char *interface = argv[1];

    struct hostent *server;
    struct sockaddr_in addr;
    int sockfd, portno, n;

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("socket failed");
        return 1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = inet_addr("10.0.0.1");

    if ( (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr))) < 0 ) {
        perror("bind failed");
        return 1;
    }

    if ( listen(sockfd, 1) < 0 ) {
        perror("listen");
        return 1;
    }

    while (1) {
        if ( (portno = accept(sockfd, (struct sockaddr *)&addr, (socklen_t*)&n)) < 0 ) {
            perror("accept");
            return 1;
        }
        printf("Got a connection from %s\n", inet_ntoa(addr.sin_addr));
        close(sockfd);
    }

    return 0;
}