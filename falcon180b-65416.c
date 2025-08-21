//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    int sockfd, newsockfd, portno, addrlen;
    char buffer[BUF_SIZE];
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=UTF-8\r\n\r\n<html><body><h1>Welcome to my Simple Web Server</h1></body></html>";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sockfd, 5);

    printf("Server listening on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(server_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&server_addr, &addrlen);
        if (newsockfd == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        send(newsockfd, message, strlen(message), 0);
        close(newsockfd);
    }

    return 0;
}