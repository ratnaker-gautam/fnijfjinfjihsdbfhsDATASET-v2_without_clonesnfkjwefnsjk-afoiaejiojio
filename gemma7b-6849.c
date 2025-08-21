//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <time.h>

#define MAX_PINGS 10
#define TIMEOUT 5

int main()
{
    int sockfd, port = 53021, attempts = 0, i, status, timeout = TIMEOUT;
    struct sockaddr_in srvaddr, cliaddr;
    char msg[1024];
    time_t start, end;

    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    srvaddr.sin_family = AF_INET;
    srvaddr.sin_port = htons(port);
    srvaddr.sin_addr.s_addr = htons(INADDR_ANY);

    for (i = 0; i < MAX_PINGS; i++)
    {
        start = time(NULL);

        if (sendto(sockfd, "Ping", 5, 0, (struct sockaddr *)&srvaddr, sizeof(srvaddr)) < 0)
        {
            perror("Error sending ping");
            return 1;
        }

        end = time(NULL);

        status = recvfrom(sockfd, msg, 1024, 0, (struct sockaddr *)&cliaddr, NULL);

        if (status < 0)
        {
            perror("Error receiving ping");
            return 1;
        }

        attempts++;

        printf("Ping %d: Reply from %s: %s\n", attempts, inet_ntoa(cliaddr.sin_addr), msg);

        if (strcmp(msg, "Pong") == 0)
        {
            printf("Connection established.\n");
            break;
        }
    }

    if (attempts == MAX_PINGS)
    {
        printf("No response from the server. Connection failed.\n");
    }

    close(sockfd);

    return 0;
}