//Gemma-7B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8888

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error opening socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    while (1)
    {
        memset(buffer, 0, 1024);
        int bytes_read = read(newsockfd, buffer, 1024);
        if (bytes_read < 0)
        {
            perror("Error reading from socket");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        memset(buffer, 0, 1024);
        int bytes_written = write(newsockfd, buffer, bytes_read);
        if (bytes_written < 0)
        {
            perror("Error writing to socket");
            exit(1);
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}