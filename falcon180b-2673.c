//Falcon-180B DATASET v1.0 Category: Networking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, clilen, client_sock;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    struct hostent *server;
    int err;

    //Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    puts("Socket created");

    memset(&serv_addr, '0', sizeof(serv_addr));

    //Set server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    //Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    puts("Socket bound");

    //Listen on socket
    if (listen(sockfd, 5) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    puts("Socket listening");

    //Accept a connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    puts("Connection accepted");

    //Send welcome message to client
    send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

    //Receive message from client
    memset(buffer, '\0', BUFFER_SIZE);
    recv(newsockfd, buffer, BUFFER_SIZE, 0);
    printf("Client message: %s", buffer);

    //Close client socket
    close(newsockfd);

    puts("Client socket closed");

    //Close server socket
    close(sockfd);

    puts("Server socket closed");

    return 0;
}