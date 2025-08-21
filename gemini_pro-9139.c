//GEMINI-pro DATASET v1.0 Category: Networking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;

    // Initialize the memory for the server address structure
    memset((char *) &serv_addr, 0, sizeof(serv_addr));

    // Set the server address family to IPv4
    serv_addr.sin_family = AF_INET;

    // Set the server port number
    portno = 5000;

    // Convert the server port number to network byte order
    serv_addr.sin_port = htons(portno);

    // Set the server IP address
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Create a socket for the server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for connections on the socket
    listen(sockfd, 5);

    // Accept a connection from a client
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("ERROR on accept");
        exit(1);
    }

    // Read data from the client
    while (1)
    {
        memset(buffer, 0, 256);
        int n = read(newsockfd, buffer, 255);
        if (n < 0)
        {
            perror("ERROR reading from socket");
            exit(1);
        }
        
        // Process the data from the client
        // ...
        
        // Write data to the client
        n = write(newsockfd, "ACK", 3);
        if (n < 0)
        {
            perror("ERROR writing to socket");
            exit(1);
        }
    }

    // Close the connection with the client
    close(newsockfd);

    // Close the socket for the server
    close(sockfd);

    return 0;
}