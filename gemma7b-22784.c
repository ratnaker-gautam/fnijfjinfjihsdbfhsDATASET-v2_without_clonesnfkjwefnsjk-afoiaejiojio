//Gemma-7B DATASET v1.0 Category: Networking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

#define LISTEN_PORT 8888

int main()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd == -1)
    {
        perror("Socket creation error");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(LISTEN_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Bind error");
        exit(1);
    }

    char buff[1024];
    int len;

    while (1)
    {
        len = recv(sockfd, buff, 1024, 0);
        if (len == -1)
        {
            perror("Receive error");
            exit(1);
        }

        if (len > 0)
        {
            printf("Received: %s", buff);
            write(sockfd, buff, len);
        }
    }

    close(sockfd);
    return 0;
}