//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8080
#define MONITOR_INTERVAL 5

int main()
{
    int sockfd, clientfd;
    struct sockaddr_in server_addr, client_addr;
    char buf[1024];
    time_t start_time, end_time, uptime;
    int flag = 0;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Binding the server to the port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Monitor loop
    while (1)
    {
        // Client connection
        clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Time start
        start_time = time(NULL);

        // Data transfer
        read(clientfd, buf, 1024);
        write(clientfd, buf, 1024);

        // Time end
        end_time = time(NULL);

        // Uptime calculation
        uptime = end_time - start_time;

        // Flag setting
        if (uptime > 0)
        {
            flag = 1;
        }

        // Close client connection
        close(clientfd);
    }

    // Flag check
    if (flag)
    {
        printf("Website is up!\n");
    }
    else
    {
        printf("Website is down.\n");
    }

    return 0;
}