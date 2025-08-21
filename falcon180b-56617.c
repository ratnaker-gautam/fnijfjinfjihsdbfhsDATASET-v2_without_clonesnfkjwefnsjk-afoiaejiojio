//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int len, n;
    struct timeval tv;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    listen(sockfd, 5);

    printf("Waiting for client to connect...\n");

    len = sizeof(cli_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &len);

    if (newsockfd < 0) {
        printf("Error accepting connection\n");
        exit(1);
    }

    printf("Connection established with client\n");

    while (1) {
        bzero(buffer, BUFFER_SIZE);

        n = read(newsockfd, buffer, BUFFER_SIZE);

        if (n == 0) {
            printf("Client disconnected\n");
            break;
        }

        printf("Received message from client: %s\n", buffer);

        tv.tv_sec = 0;
        tv.tv_usec = 100000;

        setsockopt(newsockfd, SOL_SOCKET, SO_SNDTIMEO, (char *)&tv, sizeof(tv));

        n = send(newsockfd, buffer, strlen(buffer), 0);

        if (n < 0) {
            printf("Error sending message to client\n");
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}