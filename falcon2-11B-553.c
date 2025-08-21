//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>

#define PORT 8080

void check_website_uptime()
{
    struct sockaddr_in serverAddr;
    int sockfd, n;

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Error connecting");
        exit(1);
    }

    if (send(sockfd, "GET / HTTP/1.1\r\n\r\n", 48, 0) < 0)
    {
        perror("Error sending request");
        exit(1);
    }

    if ((n = recv(sockfd, NULL, 0, 0)) < 0)
    {
        perror("Error receiving response");
        exit(1);
    }
    printf("Website is up\n");
}

void start_web_server()
{
    int sockfd, n;
    struct sockaddr_in serverAddr;
    char buffer[256];

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Error binding");
        exit(1);
    }

    listen(sockfd, 3);

    while (1)
    {
        if ((n = accept(sockfd, NULL, NULL)) < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        if (n > 0)
        {
            bzero(buffer, sizeof(buffer));
            strcpy(buffer, "Hello World\r\n");

            if (send(n, buffer, strlen(buffer), 0) < 0)
            {
                perror("Error sending response");
                exit(1);
            }
        }
    }
}

void *monitor_website_uptime(void *arg)
{
    while (1)
    {
        check_website_uptime();
        sleep(1);
    }
}

void *start_web_server_and_monitor()
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, &start_web_server, NULL);
    pthread_create(&t2, NULL, &monitor_website_uptime, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
}

int main()
{
    start_web_server_and_monitor();
    return 0;
}