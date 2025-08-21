//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define BUFFER_SIZE 4096

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    char buffer[BUFFER_SIZE];
    char request[BUFFER_SIZE];

    portno = 80;
    strcpy(request, "GET / HTTP/1.1\r\n");
    strcat(request, "Host: www.example.com\r\n");
    strcat(request, "User-Agent: MyHTTPClient/1.0\r\n");
    strcat(request, "Accept: */*\r\n");
    strcat(request, "Connection: close\r\n\r\n");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    server = gethostbyname("www.example.com");
    if (server == NULL) {
        fprintf(stderr, "ERROR, no such host\n");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr,
         (char *)&serv_addr.sin_addr.s_addr,
         server->h_length);
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    send(sockfd, request, strlen(request), 0);

    n = recv(sockfd, buffer, BUFFER_SIZE, 0);

    if (n < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    printf("Received data:\n%s", buffer);

    close(sockfd);
    return 0;
}