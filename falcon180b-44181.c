//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_SIZE 1024

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_SIZE];
    int n;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set the server address
    portno = atoi("8080");
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    
    // Bind the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);
    printf("Server is listening\n");

    while (1)
    {
        // Accept a connection
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (newsockfd < 0)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Get the client's IP address and port number
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &cli_addr.sin_addr, ip, INET_ADDRSTRLEN);
        int port = ntohs(cli_addr.sin_port);

        // Send welcome message to client
        sprintf(buffer, "Welcome to the Internet Speed Test Application! Your IP address is %s:%d\n", ip, port);
        send(newsockfd, buffer, strlen(buffer), 0);

        // Close the connection
        close(newsockfd);
    }

    return 0;
}