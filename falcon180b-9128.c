//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX 100

// Function to print error message
void error(char *message)
{
    perror(message);
    exit(0);
}

int main()
{
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("Socket failed");

    // Set the port number
    portno = 8080;

    // Set the IP address
    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the IP address to the socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("Bind failed");

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept a connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
        error("Accept failed");

    // Send a message to the client
    send(newsockfd, "Welcome to the server!", strlen("Welcome to the server!"), 0);

    // Receive a message from the client
    memset(buffer, '0', sizeof(buffer));
    valread = read(newsockfd, buffer, MAX);
    if (valread < 0)
        error("Read failed");
    else
        printf("Message from client: %s\n", buffer);

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}