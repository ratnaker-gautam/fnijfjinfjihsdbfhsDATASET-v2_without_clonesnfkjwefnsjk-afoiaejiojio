//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0)
    {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    while (1)
    {
        len = sizeof(cliaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
        if (newsockfd < 0)
        {
            perror("accept");
            exit(1);
        }

        // Read the incoming message
        char buffer[1024];
        int n = read(newsockfd, buffer, sizeof(buffer));
        if (n < 0)
        {
            perror("read");
            exit(1);
        }

        // Check if the message is a valid HTTP request
        if (strncmp(buffer, "GET /", 5) == 0)
        {
            // Send the HTTP response
            char response[] = "HTTP/1.1 200 OK\r\nContent-Length: 11\r\nContent-Type: text/plain\r\n\r\nHello World!";
            write(newsockfd, response, strlen(response));
        }
        else
        {
            // Send an error response
            char response[] = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
            write(newsockfd, response, strlen(response));
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}