//Gemma-7B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 50001
#define MAX_BUFFER_SIZE 256

int main()
{
    int sockfd, newsockfd, port, n, client_len;
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    listen(sockfd, 1);

    while (1)
    {
        client_len = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        char buffer[MAX_BUFFER_SIZE];
        n = read(newsockfd, buffer, MAX_BUFFER_SIZE);

        if (n < 0)
        {
            perror("Error reading data");
            exit(1);
        }

        printf("Received signal strength: %s\n", buffer);

        close(newsockfd);
    }

    return 0;
}