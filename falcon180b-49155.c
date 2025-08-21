//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int sockfd;
    struct sockaddr_in serveraddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        exit(0);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(25);
    inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0)
    {
        printf("Error connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    while (1)
    {
        memset(buffer, 0, sizeof(buffer));

        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        {
            printf("Error sending command\n");
            exit(0);
        }

        memset(buffer, 0, sizeof(buffer));

        if (recv(sockfd, buffer, sizeof(buffer), 0) < 0)
        {
            printf("Error receiving response\n");
            exit(0);
        }

        printf("Response: %s", buffer);
    }

    close(sockfd);

    return 0;
}