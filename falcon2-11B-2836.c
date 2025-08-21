//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int sockfd, portno, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server's address struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept a connection
    while ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&n)) > 0)
    {
        // Read data from the client
        read(newsockfd, buffer, 256);

        // Send data to the client
        write(newsockfd, buffer, strlen(buffer));

        // Close the socket
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}