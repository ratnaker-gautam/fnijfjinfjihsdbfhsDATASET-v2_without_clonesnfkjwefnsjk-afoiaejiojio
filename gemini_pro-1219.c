//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

int main()
{
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    /* Create a new socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set up the server address */
    portno = 8080;
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    /* Bind the socket to the server address */
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    /* Listen for incoming connections */
    listen(sockfd, 5);

    /* Accept incoming connections */
    clilen = sizeof(cli_addr);
    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
        {
            perror("ERROR on accept");
            exit(1);
        }

        /* Read the request from the client */
        bzero(buffer, BUF_SIZE);
        read(newsockfd, buffer, BUF_SIZE - 1);

        /* Process the request */
        if (strcmp(buffer, "GET / HTTP/1.1\r\n") == 0)
        {
            /* Send the response */
            bzero(buffer, BUF_SIZE);
            strcpy(buffer, "HTTP/1.1 200 OK\r\n");
            strcpy(buffer, strcat(buffer, "Content-Type: text/html\r\n"));
            strcpy(buffer, strcat(buffer, "\r\n"));
            strcpy(buffer, strcat(buffer, "<html><body><h1>Hello, world!</h1></body></html>\r\n"));
            write(newsockfd, buffer, strlen(buffer));
        }
        else
        {
            /* Send a 404 error */
            bzero(buffer, BUF_SIZE);
            strcpy(buffer, "HTTP/1.1 404 Not Found\r\n");
            strcpy(buffer, strcat(buffer, "Content-Type: text/html\r\n"));
            strcpy(buffer, strcat(buffer, "\r\n"));
            strcpy(buffer, strcat(buffer, "<html><body><h1>404 Not Found</h1></body></html>\r\n"));
            write(newsockfd, buffer, strlen(buffer));
        }

        /* Close the connection */
        close(newsockfd);
    }

    /* Close the socket */
    close(sockfd);

    return 0;
}