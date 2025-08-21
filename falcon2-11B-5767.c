//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0)
    {
        perror("listen error");
        exit(EXIT_FAILURE);
    }

    while (1)
    {
        sockfd = accept(sockfd, (struct sockaddr *)&serv_addr, (socklen_t*)&n);

        if (sockfd < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        memset(buffer, 0, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));

        if (n < 0)
        {
            perror("read error");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s\n", buffer);

        memset(buffer, 0, sizeof(buffer));
        n = write(sockfd, "Hello, World!", strlen("Hello, World!"));

        if (n < 0)
        {
            perror("write error");
            exit(EXIT_FAILURE);
        }

        printf("Sent: %s\n", buffer);

        close(sockfd);
        break;
    }

    close(sockfd);
    return 0;
}