//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char response[] = "HTTP/1.0 200 OK\r\n"
                      "Content-Type: text/html\r\n"
                      "Content-Length: 13\r\n"
                      "\r\n"
                      "Hello World!\r\n";

    /* Create a TCP socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set up server's address struct */
    portno = 80; /* reserve port 80 for HTTP */
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(portno);

    /* Bind to the port */
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Now listen for incoming connections */
    listen(sockfd, 5);
    printf("Listening on port %d\n", portno);

    while (1) {
        /* Accept a connection */
        bzero(buffer, 1024);
        n = sizeof(serv_addr);
        sockfd = accept(sockfd, (struct sockaddr *) &serv_addr, &n);
        if (sockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        /* Get request from client */
        n = recv(sockfd, buffer, 1024, 0);
        if (n < 0) {
            perror("ERROR receiving request");
            exit(1);
        }

        /* Print out received request */
        printf("%s", buffer);

        /* Send back response */
        n = send(sockfd, response, strlen(response), 0);
        if (n < 0) {
            perror("ERROR sending response");
            exit(1);
        }

        close(sockfd);
        sleep(1);
    }

    return 0;
}