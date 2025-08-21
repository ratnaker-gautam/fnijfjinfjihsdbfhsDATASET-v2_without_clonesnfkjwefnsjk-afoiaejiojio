//Gemma-7B DATASET v1.0 Category: Checksum Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>
#include <netinet/tcp.h>

int main()
{
    int sockfd, newsockfd, clilen;
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    clilen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);

    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    char buffer[1024];
    recv(newsockfd, buffer, 1024, 0);

    int checksum = 0;
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        checksum += buffer[i];
    }

    send(newsockfd, "Checksum: " + checksum, 16, 0);

    close(newsockfd);
    close(sockfd);

    return 0;
}