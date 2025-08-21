//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen, nread;
    char buffer[1024], hostname[256];
    struct sockaddr_in serv_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    while (1)
    {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        nread = read(newsockfd, buffer, 1024);
        if (nread < 0)
        {
            perror("Error reading data");
            continue;
        }

        hostname[0] = '\0';
        gethostname(buffer, hostname);

        printf("Client connected from: %s\n", hostname);

        write(newsockfd, "Hello, world!", 13);

        close(newsockfd);
    }

    return 0;
}