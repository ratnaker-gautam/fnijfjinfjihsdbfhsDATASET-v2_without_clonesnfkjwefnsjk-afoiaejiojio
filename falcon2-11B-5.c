//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    struct hostent *he;
    struct sockaddr_in sin;
    int sockfd, portno;
    int count;
    char buffer[1024];
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    count = 0;

    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = inet_addr(argv[1]);
    sin.sin_port = htons(9);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    while (count < 5) {
        if (send(sockfd, "Echo Request\r\n", 16, 0) < 0) {
            perror("ERROR sending request");
            exit(1);
        }
        printf("Waiting for response...\n");
        if (recv(sockfd, buffer, 1024, 0) < 0) {
            perror("ERROR receiving response");
            exit(1);
        }
        printf("Response received: %s\n", buffer);
        count++;
    }

    printf("IP addresses of responding nodes:\n");
    for (i = 0; i < count; i++) {
        printf("%s\n", buffer);
    }

    close(sockfd);
    return 0;
}