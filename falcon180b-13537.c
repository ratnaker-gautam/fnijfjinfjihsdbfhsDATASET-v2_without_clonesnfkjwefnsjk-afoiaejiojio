//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 21
#define MAX 1024

int main(int argc, char *argv[])
{

    int sockfd, newsockfd;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    char buffer[MAX];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("Error opening socket\n");
        exit(0);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    while (1)
    {
        memset(buffer, 0, MAX);

        printf("Enter command: ");
        fgets(buffer, MAX, stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) < 0)
        {
            printf("Error sending command\n");
            exit(0);
        }

        memset(buffer, 0, MAX);

        if (recv(sockfd, buffer, MAX, 0) < 0)
        {
            printf("Error receiving response\n");
            exit(0);
        }

        printf("Response: %s\n", buffer);
    }

    close(sockfd);

    return 0;
}