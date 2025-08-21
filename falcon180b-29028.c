//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 512

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clientlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    portno = 8080;

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    printf("Server is waiting for connections...\n");

    listen(sockfd, 5);
    clientlen = sizeof(cli_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);
    if (newsockfd < 0) {
        printf("Error accepting connection\n");
        exit(1);
    }

    printf("Connection accepted on port %d\n", portno);

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        if (recv(newsockfd, buffer, BUFFER_SIZE, 0) < 0) {
            printf("Error receiving data\n");
            exit(1);
        }
        printf("Received message: %s\n", buffer);

        strcpy(buffer, "Message received by server");
        if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
            printf("Error sending data\n");
            exit(1);
        }
        printf("Message sent to client\n");
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}