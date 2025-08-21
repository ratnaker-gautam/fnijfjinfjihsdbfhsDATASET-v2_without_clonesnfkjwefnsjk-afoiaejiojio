//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Create a TCP socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket");
        exit(1);
    }

    // Set the socket options
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the local address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
    {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1)
    {
        perror("listen");
        exit(1);
    }

    // Accept a connection from a client
    len = sizeof(cliaddr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len)) == -1)
    {
        perror("accept");
        exit(1);
    }

    // Read the message from the client
    memset(buffer, 0, sizeof(buffer));
    if (read(newsockfd, buffer, sizeof(buffer)) == -1)
    {
        perror("read");
        exit(1);
    }

    // Process the message
    printf("Message received: %s\n", buffer);

    // Send a response to the client
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "Hello from the server!");
    if (write(newsockfd, buffer, sizeof(buffer)) == -1)
    {
        perror("write");
        exit(1);
    }

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}