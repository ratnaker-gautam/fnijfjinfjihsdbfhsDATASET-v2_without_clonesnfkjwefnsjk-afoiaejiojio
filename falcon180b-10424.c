//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LENGTH 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_LENGTH];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket failed");
        exit(1);
    }

    // Set up server address
    portno = 25; // SMTP port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    // Listen on the socket
    listen(sockfd, 5);

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
    if (newsockfd < 0)
    {
        perror("accept failed");
        exit(1);
    }

    // Send welcome message
    send(newsockfd, "220 Welcome to SMTP client\r\n", strlen("220 Welcome to SMTP client\r\n"), 0);

    // Receive data from client
    while ((n = recv(newsockfd, buffer, MAX_LENGTH, 0)) > 0)
    {
        // Convert all characters to uppercase
        for (int i = 0; i < n; i++)
        {
            buffer[i] = toupper(buffer[i]);
        }

        // Send response to client
        send(newsockfd, buffer, n, 0);
    }

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}