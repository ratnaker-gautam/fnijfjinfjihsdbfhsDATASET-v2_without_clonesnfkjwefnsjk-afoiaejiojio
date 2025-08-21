//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char **argv) {
    int sockfd, newsockfd, portno, clilen, i;
    char buffer[1025];
    struct sockaddr_in serv_addr, cli_addr;
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 1024\r\n\r\n<!DOCTYPE html>\n<html>\n<head>\n<title>Alan Turing Web Server</title>\n</head>\n<body>\n<h1>Welcome to the Alan Turing Web Server</h1>\n<p>This is a simple web server written in C.</p>\n</body>\n</html>";
    int len;

    portno = 8080;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(1);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    puts("Server is listening...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("accept failed");
            exit(1);
        }

        send(newsockfd, message, strlen(message), 0);
        close(newsockfd);
    }

    return 0;
}