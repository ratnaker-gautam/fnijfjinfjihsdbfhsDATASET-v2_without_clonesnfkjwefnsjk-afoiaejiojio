//Gemma-7B DATASET v1.0 Category: Networking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, portno = 666;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

        memset(buffer, 0, 1024);
        read(newsockfd, buffer, 1024);
        printf("Received: %s\n", buffer);

        memset(buffer, 0, 1024);
        strcpy(buffer, "Hello, client!");
        write(newsockfd, buffer, strlen(buffer));

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}