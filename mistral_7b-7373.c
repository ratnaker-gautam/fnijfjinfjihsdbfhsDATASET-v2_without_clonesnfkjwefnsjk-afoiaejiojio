//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    char buffer[BUFFER_SIZE];
    char request[BUFFER_SIZE];

    bzero(request, BUFFER_SIZE);
    strcat(request, "GET / HTTP/1.1\r\n");
    strcat(request, "Host: ");
    server = gethostbyname("www.example.com");
    if (server == NULL) {
        fprintf(stderr, "ERROR, no such host\n");
        exit(EXIT_FAILURE);
    }
    strcat(request, inet_ntoa(*(struct in_addr *)server->h_addr));
    strcat(request, ":80\r\n");
    strcat(request, "Connection: keep-alive\r\n");
    strcat(request, "User-Agent: C-HTTP-Client/1.0\r\n");
    strcat(request, "\r\n");

    portno = atoi(getenv("PORT"));
    if (portno <= 0) {
        fprintf(stderr, "Could not get the port number\n");
        exit(EXIT_FAILURE);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        die("ERROR opening socket");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = inet_addr(inet_ntoa(*(struct in_addr *)server->h_addr));

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        die("ERROR connecting");
    }

    send(sockfd, request, strlen(request), 0);

    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        die("ERROR reading from socket");
    }

    printf("%s\n", buffer);

    close(sockfd);
    return EXIT_SUCCESS;
}