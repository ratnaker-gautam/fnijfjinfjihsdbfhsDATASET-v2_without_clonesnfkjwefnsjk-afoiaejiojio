//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

#define MAX_SIZE 1024

int main() {
    int sockfd, portno, n;
    char buffer[MAX_SIZE];
    struct sockaddr_in serverAddr;
    struct sockaddr_in clientAddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serverAddr, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(80);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        clientAddr.sin_family = AF_INET;
        clientAddr.sin_port = 0;
        clientAddr.sin_addr.s_addr = INADDR_ANY;
        n = sizeof(clientAddr);

        if ((sockfd = accept(sockfd, (struct sockaddr *) &clientAddr, &n)) < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        printf("Got a connection from %s\n", inet_ntoa(clientAddr.sin_addr));

        while ((n = read(sockfd, buffer, MAX_SIZE)) > 0) {
            printf("Received %d bytes from %s\n", n, inet_ntoa(clientAddr.sin_addr));
            send(sockfd, buffer, n, 0);
        }

        close(sockfd);
    }

    return 0;
}