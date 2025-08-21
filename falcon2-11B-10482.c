//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>
#include <errno.h>

#define MAX_LINE 1024

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_LINE];
    struct hostent *server;
    char url[] = "http://www.google.com";

    signal(SIGPIPE, SIG_IGN);

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("ERROR opening socket\n");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(80);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("ERROR on binding\n");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        printf("ERROR on listening\n");
        exit(1);
    }

    while (1) {
        portno = accept(sockfd, (struct sockaddr *) NULL, NULL);

        if (portno < 0) {
            printf("ERROR on accept\n");
            exit(1);
        }

        printf("Got a connection from %s\n", inet_ntoa(serv_addr.sin_addr));

        while ((n = read(portno, buffer, MAX_LINE)) > 0) {
            printf("Client said: %s\n", buffer);
            if (strcmp(buffer, "GET ") == 0) {
                strcpy(buffer, "HTTP/1.0 200 OK\r\n\r\n");
                strcat(buffer, "Hello, World!\r\n");
                write(portno, buffer, strlen(buffer));
            } else if (strcmp(buffer, "GET /index.html") == 0) {
                strcpy(buffer, "HTTP/1.0 200 OK\r\n\r\n");
                strcat(buffer, "<html><head><title>Hello, World!</title></head><body><h1>Hello, World!</h1></body></html>");
                write(portno, buffer, strlen(buffer));
            } else if (strcmp(buffer, "GET /") == 0) {
                strcpy(buffer, "HTTP/1.0 200 OK\r\n\r\n");
                strcat(buffer, "<html><head><title>Hello, World!</title></head><body><h1>Hello, World!</h1></body></html>");
                write(portno, buffer, strlen(buffer));
            } else {
                strcpy(buffer, "HTTP/1.0 404 Not Found\r\n\r\n");
                strcat(buffer, "Not Found\r\n");
                write(portno, buffer, strlen(buffer));
            }
        }

        printf("Closing connection with client\n");
        close(portno);
    }

    return 0;
}