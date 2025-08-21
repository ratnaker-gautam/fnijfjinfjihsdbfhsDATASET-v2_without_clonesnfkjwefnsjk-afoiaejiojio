//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024
#define SERVER "ftp.example.com"

int main() {
    int sockfd, newsockfd, portno, clilen, i;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serveraddr, clientaddr;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Failed to create socket\n");
        exit(0);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr(SERVER);
    serveraddr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        printf("Failed to connect to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        fgets(buffer, BUFFER_SIZE, stdin);

        i = send(sockfd, buffer, strlen(buffer), 0);

        if (i == 0) {
            printf("Server disconnected\n");
            exit(0);
        }

        bzero(buffer, BUFFER_SIZE);
        i = recv(sockfd, buffer, BUFFER_SIZE, 0);

        if (i == 0) {
            printf("Server disconnected\n");
            exit(0);
        }

        printf("%s", buffer);
    }

    close(sockfd);

    return 0;
}