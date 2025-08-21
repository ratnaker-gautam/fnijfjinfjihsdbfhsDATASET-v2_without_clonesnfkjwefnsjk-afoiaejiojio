//Gemma-7B DATASET v1.0 Category: Firewall ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd, clientlen, n, i, flag = 0, buff_size = 1024;
    char buffer[buff_size], client_ip[20];
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Client information
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

    // Data transfer
    while (flag == 0)
    {
        n = read(newsockfd, buffer, buff_size);
        if (n > 0)
        {
            printf("Client: %s, Message: %s\n", client_ip, buffer);
            write(newsockfd, buffer, n);
        }
        else if (n == 0)
        {
            flag = 1;
            printf("Client: %s, Disconnected\n", client_ip);
        }
        else
        {
            perror("Error reading/writing");
            flag = 1;
        }
    }

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}