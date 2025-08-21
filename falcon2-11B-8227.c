//Falcon2-11B DATASET v1.0 Category: Networking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <host> [<port>]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    if (argc == 3) {
        portno = atoi(argv[2]);
    } else {
        portno = 1234;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "ERROR opening socket\n");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);

    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "ERROR, invalid address\n");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "ERROR connecting\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        char buffer[256];
        printf("Enter message: ");
        fgets(buffer, sizeof(buffer), stdin);

        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("ERROR writing to socket");
        } else {
            printf("Sent message\n");
        }

        char response[256];
        n = read(sockfd, response, sizeof(response));
        if (n < 0) {
            perror("ERROR reading from socket");
        } else {
            printf("Received message: %s\n", response);
        }
    }

    close(sockfd);
    return 0;
}