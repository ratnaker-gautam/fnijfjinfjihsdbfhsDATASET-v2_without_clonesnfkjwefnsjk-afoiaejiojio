//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>

#define MAX_MESSAGE_LENGTH 256
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, new_sockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen;
    char buffer[BUFFER_SIZE];
    char msg[MAX_MESSAGE_LENGTH];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi("5000"));

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(sockfd, 5) < 0)
    {
        perror("ERROR on listening");
        exit(1);
    }

    printf("Waiting for connection...\n");

    for (;;)
    {
        if ((new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen)) < 0)
        {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connected with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1)
        {
            bzero(buffer, BUFFER_SIZE);
            read(new_sockfd, buffer, BUFFER_SIZE);

            if (buffer[0] == 'Q')
                break;

            printf("Received: %s\n", buffer);
            write(new_sockfd, buffer, strlen(buffer));
        }

        close(new_sockfd);
    }

    close(sockfd);
    return 0;
}