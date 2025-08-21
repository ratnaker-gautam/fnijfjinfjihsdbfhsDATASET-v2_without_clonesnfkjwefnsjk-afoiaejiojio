//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 110
#define MAX_LINE 1024
#define USER "your_username"
#define PASSWORD "your_password"
#define SERVER "pop3.example.com"

int main(int argc, char *argv[])
{
    int sockfd, n;
    char buffer[MAX_LINE];
    char *p;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    printf("Socket created successfully\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    if (send(sockfd, USER, strlen(USER), 0) < 0)
    {
        printf("Error sending username\n");
        exit(1);
    }

    if (send(sockfd, PASSWORD, strlen(PASSWORD), 0) < 0)
    {
        printf("Error sending password\n");
        exit(1);
    }

    if (send(sockfd, "\r\n", 2, 0) < 0)
    {
        printf("Error sending CR LF\n");
        exit(1);
    }

    while (1)
    {
        bzero(buffer, MAX_LINE);
        n = read(sockfd, buffer, MAX_LINE);

        if (n < 0)
        {
            printf("Error reading from server\n");
            exit(1);
        }

        buffer[n] = '\0';
        printf("Server: %s", buffer);

        p = strtok(buffer, "\r\n");

        while (p!= NULL)
        {
            if (strncmp(p, "+OK", 3) == 0)
            {
                printf("Authentication successful\n");
                break;
            }

            p = strtok(NULL, "\r\n");
        }
    }

    close(sockfd);

    return 0;
}