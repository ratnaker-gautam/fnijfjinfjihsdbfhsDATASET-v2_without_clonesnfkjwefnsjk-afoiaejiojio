//Gemma-7B DATASET v1.0 Category: Networking ; Style: retro
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_MSG_LEN 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    clientlen = sizeof(client_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    char message[MAX_MSG_LEN];

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    while (1)
    {
        int bytes_read = read(newsockfd, message, MAX_MSG_LEN);
        if (bytes_read > 0)
        {
            printf("Received: %s\n", message);
            write(newsockfd, message, bytes_read);
        }
        else if (bytes_read == 0)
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