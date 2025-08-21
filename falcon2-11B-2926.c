//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 143

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s hostname\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_aton(argv[1], &serv_addr.sin_addr) == 0) {
        fprintf(stderr, "Invalid address\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    printf("Connected to IMAP server\n");
    printf("IMAP> ");

    while (1) {
        bzero(buffer, 256);
        n = read(sockfd, buffer, 255);
        if (n <= 0) {
            perror("read failed");
            exit(1);
        }
        buffer[n] = '\0';

        if (buffer[0] == 'q')
            break;

        printf("IMAP> %s\n", buffer);
    }

    printf("Disconnected from IMAP server\n");
    close(sockfd);

    return 0;
}