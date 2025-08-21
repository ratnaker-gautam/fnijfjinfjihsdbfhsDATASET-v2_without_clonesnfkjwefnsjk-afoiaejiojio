//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: creative
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket creation failed");
        return 1;
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        return 1;
    }

    listen(sockfd, 5);

    while (1)
    {
        sockfd = accept(sockfd, NULL, NULL);
        if (sockfd < 0)
        {
            perror("accept");
            continue;
        }

        printf("Connection accepted\n");

        char buffer[1024];
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0)
        {
            perror("read failed");
            close(sockfd);
            continue;
        }

        write(sockfd, buffer, n);

        close(sockfd);
    }

    return 0;
}