//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    int sockfd, numbytes;
    char buffer[1024];
    struct hostent *host;
    struct sockaddr_in serv_addr;
    int opt = 1;
    char *ip;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    ip = argv[1];
    if ((host = gethostbyname(ip)) == NULL) {
        fprintf(stderr, "Error: No such host\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Error: Socket creation failed\n");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);
    serv_addr.sin_port = htons(80);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "Error: Connection failed\n");
        exit(1);
    }

    while (1) {
        numbytes = recv(sockfd, buffer, 1024, 0);
        if (numbytes <= 0) {
            fprintf(stderr, "Error: Ping failed\n");
            exit(1);
        }
        printf("Ping response: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}