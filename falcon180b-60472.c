//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "localhost"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, clientfd, serverfd;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error: Socket creation failed\n");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    serveraddr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error: Connection with server failed\n");
        exit(1);
    }

    while (1) {
        int newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, sizeof(clientaddr));

        if (newsockfd == -1) {
            printf("Error: Accept failed\n");
            exit(1);
        }

        printf("New connection from %s:%d\n", inet_ntoa(clientaddr.sin_addr), ntohs(clientaddr.sin_port));

        while (1) {
            bzero(buffer, BUFFER_SIZE);

            int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);

            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                break;
            }

            send(sockfd, buffer, bytes_received, 0);

            if (bytes_received == 0) {
                printf("Server disconnected\n");
                break;
            }
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}