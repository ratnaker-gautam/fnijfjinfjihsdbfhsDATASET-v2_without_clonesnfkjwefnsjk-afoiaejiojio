//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_HOST "localhost"
#define SERVER_PORT 8080

int main()
{
    int sockfd, result, i, j, k;
    struct sockaddr_in server_addr;
    struct timeval timeout;
    char buf[1024];

    time_t start_time, end_time;
    double duration;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_HOST);

    timeout.tv_sec = 2;
    timeout.tv_usec = 0;

    for (k = 0; k < 10; k++)
    {
        start_time = time(NULL);
        result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
        end_time = time(NULL);

        if (result == 0)
        {
            printf("Connection successful!\n");

            sprintf(buf, "Hello, world!");
            write(sockfd, buf, strlen(buf));

            read(sockfd, buf, 1024);
            printf("Server response: %s\n", buf);

            duration = (double)(end_time - start_time) / CLOCKS_PER_SEC;
            printf("Connection duration: %.2f seconds\n", duration);
        }
        else
        {
            perror("Error connecting to server");
        }

        sleep(1);
    }

    close(sockfd);

    return 0;
}