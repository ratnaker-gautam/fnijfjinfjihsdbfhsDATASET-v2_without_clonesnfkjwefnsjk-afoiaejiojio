//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: sophisticated
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serverSock, clientSock;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serverSock.sin_family = AF_INET;
    serverSock.sin_port = htons(8080);
    serverSock.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serverSock, sizeof(serverSock)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    newsockfd = accept(sockfd, (struct sockaddr *)&clientSock, NULL);

    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    printf("Client connected: %s:%d\n", inet_ntoa(clientSock.sin_addr), ntohs(clientSock.sin_port));

    while (1)
    {
        int bytesRead = read(newsockfd, buffer, 1024);

        if (bytesRead < 0)
        {
            perror("Error reading from socket");
            exit(1);
        }

        if (bytesRead == 0)
        {
            printf("Client disconnected\n");
            break;
        }

        printf("Client: %s\n", buffer);

        int bytesSent = write(newsockfd, buffer, bytesRead);

        if (bytesSent < 0)
        {
            perror("Error writing to socket");
            exit(1);
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}