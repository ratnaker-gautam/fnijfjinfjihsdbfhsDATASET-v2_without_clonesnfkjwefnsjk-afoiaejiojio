//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define USERNAME "username"
#define PASSWORD "password"

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char username[50] = USERNAME;
    char password[50] = PASSWORD;
    char response[BUFFER_SIZE];
    int n;

    printf("POP3 Client\n");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    portno = 110;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    inet_pton(AF_INET, "pop.gmail.com", &serv_addr.sin_addr);

    connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    send(sockfd, "USER ", 5, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    send(sockfd, "PASS ", 5, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    send(sockfd, "STAT ", 5, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    send(sockfd, "LIST ", 5, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    send(sockfd, "RETR 1 ", 7, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    send(sockfd, "DELE 1 ", 7, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    send(sockfd, "QUIT ", 5, 0);
    recv(sockfd, response, BUFFER_SIZE, 0);
    printf("Server response: %s\n", response);

    close(sockfd);
    return 0;
}