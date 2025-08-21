//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, portno, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;

    char buffer[256];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(12345);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen)) < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    printf("Connected to client\n");

    while (1) {
        if (recv(newsockfd, buffer, sizeof(buffer), 0) < 0) {
            perror("ERROR receiving data");
            exit(1);
        }

        printf("Received data: %s\n", buffer);

        if (send(newsockfd, "HAHAHAHAHA\n", 11, 0) < 0) {
            perror("ERROR sending data");
            exit(1);
        }

        printf("Sent data: HAHAHAHAHA\n");
    }

    close(sockfd);
    close(newsockfd);

    return 0;
}