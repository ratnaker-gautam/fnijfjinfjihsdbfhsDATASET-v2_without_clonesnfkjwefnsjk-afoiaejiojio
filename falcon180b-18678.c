//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define MAX 1024
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno = PORT;
    unsigned int clilen;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("socket failed");
        exit(0);
    }

    puts("socket created");

    // set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        printf("setsockopt");
        exit(0);
    }

    puts("setsockopt done");

    // fill serv_addr struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // bind the name to the socket
    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("bind failed");
        exit(0);
    }

    puts("bind done");

    // start listening
    if (listen(sockfd, 3) < 0)
    {
        printf("listen");
        exit(0);
    }

    puts("listening...");

    // accept a connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);

    if (newsockfd < 0)
    {
        printf("accept");
        exit(0);
    }

    puts("connection accepted");

    // send welcome message
    send(newsockfd, "welcome to the server", strlen("welcome to the server"), 0);

    // receive a message from client
    bzero(buffer, MAX);
    recv(newsockfd, buffer, MAX, 0);

    printf("client message : %s", buffer);

    // close sockets
    close(newsockfd);
    close(sockfd);

    return 0;
}