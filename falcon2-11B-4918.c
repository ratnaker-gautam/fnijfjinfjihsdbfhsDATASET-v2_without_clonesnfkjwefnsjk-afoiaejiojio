//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 110

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s username\n", argv[0]);
        exit(1);
    }

    struct sockaddr_in server;
    int sockfd;
    int rc;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    bzero((char *) &server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    if ((rc = inet_pton(AF_INET, argv[1], &server.sin_addr)) <= 0) {
        fprintf(stderr, "inet_pton: %s\n", gai_strerror(rc));
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    char buffer[256];
    int num_bytes;

    printf("Enter your username: ");
    fgets(buffer, sizeof(buffer), stdin);

    printf("Enter your password: ");
    fgets(buffer, sizeof(buffer), stdin);

    num_bytes = write(sockfd, buffer, strlen(buffer));
    if (num_bytes < 0) {
        perror("write");
        exit(1);
    }

    printf("Enter your email address: ");
    fgets(buffer, sizeof(buffer), stdin);

    num_bytes = write(sockfd, buffer, strlen(buffer));
    if (num_bytes < 0) {
        perror("write");
        exit(1);
    }

    num_bytes = read(sockfd, buffer, sizeof(buffer));
    if (num_bytes < 0) {
        perror("read");
        exit(1);
    }

    printf("Server response: %s\n", buffer);

    close(sockfd);

    return 0;
}