//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {

    int sockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int buflen = sizeof(buffer);

    /* Create socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    /* Prepare server's address structure */
    portno = 80; /* 80 is the default port for HTTP */
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    /* Bind the socket */
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    /* Listen to the socket */
    if (listen(sockfd, 3) < 0) {
        printf("Listen failed\n");
        exit(1);
    }

    printf("Server is listening on port %d...\n", portno);

    /* Accept a connection */
    bzero((char *) &cli_addr, sizeof(cli_addr));
    socklen_t clilen = sizeof(cli_addr);
    while (1) {
        sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (sockfd < 0) {
            printf("Accept failed\n");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        /* Read from the socket */
        bzero(buffer, 1024);
        n = read(sockfd, buffer, buflen);
        if (n <= 0) {
            printf("Read failed\n");
            close(sockfd);
            exit(1);
        }

        /* Send back the HTTP response */
        send(sockfd, "HTTP/1.1 200 OK\r\n", strlen("HTTP/1.1 200 OK\r\n"), 0);
        send(sockfd, "Content-Type: text/html\r\n\r\n", strlen("Content-Type: text/html\r\n\r\n"), 0);
        send(sockfd, buffer, n, 0);

        /* Close the socket */
        close(sockfd);
    }

    return 0;
}