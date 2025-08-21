//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: brave
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>

int main()
{
    int sockfd, newsockfd, portno = 8080;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        return -1;
    }

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return -1;
    }

    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

    while (1)
    {
        int nread = read(newsockfd, buffer, 1024);
        if (nread > 0)
        {
            printf("Received: %s\n", buffer);
            write(newsockfd, buffer, nread);
        }
        else if (nread == 0)
        {
            printf("Client disconnected.\n");
            break;
        }
        else
        {
            perror("Error reading/writing");
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}