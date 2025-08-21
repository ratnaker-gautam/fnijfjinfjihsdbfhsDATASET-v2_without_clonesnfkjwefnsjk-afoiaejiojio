//Falcon-180B DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char **argv)
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[1024];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    puts("Socket created");

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        printf("Error setting socket option\n");
        exit(1);
    }

    puts("Socket options set");

    // Bind the socket to an address and port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    puts("Socket bound to port 8080");

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    puts("Socket listening for connections");

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr));
    if (newsockfd < 0)
    {
        printf("Error accepting connection\n");
        exit(1);
    }

    puts("Connection accepted");

    // Receive data from client
    while (1)
    {
        bzero(buffer, 1024);
        read(newsockfd, buffer, 1024);
        printf("Received data: %s\n", buffer);
    }

    // Close sockets
    close(newsockfd);
    close(sockfd);

    return 0;
}