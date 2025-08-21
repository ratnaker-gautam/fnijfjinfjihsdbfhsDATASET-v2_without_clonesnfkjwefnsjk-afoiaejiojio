//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main()
{
    // Declare the socket variables
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];

    // Create the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Cannot create socket\n");
        return -1;
    }

    // Set the port number
    portno = 8080;

    // Set the server address
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Cannot bind socket\n");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0)
    {
        printf("Cannot listen on socket\n");
        return -1;
    }

    // Accept incoming connections
    while (1)
    {
        clilen = sizeof(struct sockaddr_in);
        newsockfd = accept(sockfd, (struct sockaddr *)&serv_addr, &clilen);
        if (newsockfd < 0)
        {
            printf("Cannot accept connection\n");
            continue;
        }

        // Receive data from the client
        memset(buffer, 0, sizeof(buffer));
        int n = recv(newsockfd, buffer, sizeof(buffer), 0);
        if (n < 0)
        {
            printf("Cannot receive data\n");
            continue;
        }

        // Print the data received from the client
        printf("Received data from client: %s\n", buffer);

        // Send data to the client
        char *message = "Hello from the server\n";
        n = send(newsockfd, message, strlen(message), 0);
        if (n < 0)
        {
            printf("Cannot send data\n");
            continue;
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}