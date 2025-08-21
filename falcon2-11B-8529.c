//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: lively
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>
#include <errno.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    struct timeval tv;
    int timeout;

    int flag = 0;
    pthread_t thread;

    char buffer[1024] = {'\0'};

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        exit(1);
    }

    portno = htons(8080);

    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = portno;

    server = gethostbyname("localhost");

    if (server == NULL)
    {
        perror("gethostbyname");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *)server, sizeof(serv_addr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    listen(sockfd, 5);

    while (1)
    {
        tv.tv_sec = 5;
        tv.tv_usec = 0;

        timeout = (int) tv.tv_sec * 1000 + (int) tv.tv_usec / 1000;

        if ((n = accept(sockfd, (struct sockaddr *)NULL, NULL)) < 0)
        {
            perror("accept");
            exit(1);
        }

        while (1)
        {
            n = read(n, buffer, sizeof(buffer));
            if (n < 0)
            {
                perror("read");
                break;
            }

            buffer[n] = '\0';
            printf("%s", buffer);

            if (strcmp(buffer, "quit") == 0)
            {
                close(n);
                flag = 1;
                break;
            }

            write(n, "acknowledge\n", sizeof("acknowledge\n"));
            if (write(n, "message from server\n", sizeof("message from server\n"))!= sizeof("message from server\n"))
            {
                perror("write");
                close(n);
                break;
            }

            close(n);
            break;
        }

        if (flag == 1)
            break;

        close(sockfd);
        sleep(1);
    }

    close(sockfd);

    return 0;
}