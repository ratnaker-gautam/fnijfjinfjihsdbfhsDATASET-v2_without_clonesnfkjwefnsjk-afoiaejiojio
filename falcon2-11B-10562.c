//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Error in socket creation");
        exit(EXIT_FAILURE);
    }

    portno = 12345; // Specify the port number to listen on
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error in binding");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0)
    {
        perror("Error in listening");
        exit(EXIT_FAILURE);
    }

    while (1)
    {
        sockfd = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &n);
        if (sockfd < 0)
        {
            perror("Error in accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from: %s\n", inet_ntoa(serv_addr.sin_addr));

        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0)
        {
            perror("Error in reading");
            exit(EXIT_FAILURE);
        }
        else if (n == 0)
        {
            printf("Client disconnected\n");
            close(sockfd);
            break;
        }
        else
        {
            printf("Message received: %s\n", buffer);
            n = write(sockfd, buffer, n);
            if (n < 0)
            {
                perror("Error in writing");
                exit(EXIT_FAILURE);
            }
        }
    }

    close(sockfd);
    return 0;
}