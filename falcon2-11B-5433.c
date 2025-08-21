//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(12345);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 3) < 0)
    {
        perror("ERROR on listen");
        exit(1);
    }

    while (1)
    {
        sockfd = accept(sockfd, NULL, NULL);
        if (sockfd < 0)
        {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from: %s\n", inet_ntoa(serv_addr.sin_addr));
        printf("Enter the command: ");
        n = read(sockfd, buffer, 256);
        if (n < 0)
        {
            perror("ERROR reading from socket");
            exit(1);
        }

        if (strcmp(buffer, "light on") == 0)
        {
            printf("Light is ON\n");
        }
        else if (strcmp(buffer, "light off") == 0)
        {
            printf("Light is OFF\n");
        }
        else
        {
            printf("Invalid command\n");
        }

        close(sockfd);
    }

    close(sockfd);
    return 0;
}