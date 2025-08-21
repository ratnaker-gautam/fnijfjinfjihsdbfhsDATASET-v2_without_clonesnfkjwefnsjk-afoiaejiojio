//Gemma-7B DATASET v1.0 Category: Networking ; Style: light-weight
#include <stdio.h>
#include <netdb.h>
#include <stdlib.h>

int main()
{
    int sockfd;
    struct sockaddr_in sock_addr;
    char buf[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(8080);
    sock_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    printf("Client connected to server.\n");

    while (1)
    {
        printf("Enter a message: ");
        fgets(buf, 1024, stdin);

        if (strcmp(buf, "quit") == 0)
        {
            break;
        }

        send(sockfd, buf, strlen(buf) + 1, 0);

        recv(sockfd, buf, 1024, 0);

        printf("Server: %s\n", buf);
    }

    close(sockfd);

    return 0;
}