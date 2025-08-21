//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
    int sockfd, valread;
    struct sockaddr_in servaddr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    memset((char *) &servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);
    printf("Waiting for connection...\n");
    valread = accept(sockfd, (struct sockaddr *) NULL, NULL);
    if (valread < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    printf("Connected to %s:%d\n", inet_ntoa(servaddr.sin_addr), ntohs(servaddr.sin_port));
    while (1) {
        valread = recv(sockfd, buffer, BUF_SIZE, 0);
        if (valread < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        printf("%s\n", buffer);
        send(sockfd, buffer, BUF_SIZE, 0);
    }

    close(sockfd);
    return 0;
}