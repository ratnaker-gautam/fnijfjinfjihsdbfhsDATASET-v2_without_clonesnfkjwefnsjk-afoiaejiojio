//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in serv_addr;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("connect");
        return 1;
    }

    char buffer[1024];
    bzero(buffer, sizeof(buffer));
    int n = read(sockfd, buffer, sizeof(buffer));
    if (n == -1) {
        perror("read");
        return 1;
    }
    printf("Received: %s\n", buffer);

    char msg[1024];
    printf("Enter a message: ");
    fgets(msg, sizeof(msg), stdin);

    if (send(sockfd, msg, strlen(msg), 0) == -1) {
        perror("send");
        return 1;
    }

    close(sockfd);
    return 0;
}