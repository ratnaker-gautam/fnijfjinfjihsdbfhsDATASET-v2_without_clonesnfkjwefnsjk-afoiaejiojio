//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <errno.h>

#define TRUE    1
#define FALSE   0
#define PORT    12345
#define MAX     1024

int main(int argc, char *argv[])
{
    int listenSock, clientSock;
    struct sockaddr_in serverAddr, clientAddr;
    int addrLen;
    char buffer[MAX];

    if ((listenSock = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(listenSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listenSock, 5) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE)
    {
        addrLen = sizeof(clientAddr);
        if ((clientSock = accept(listenSock, (struct sockaddr *)&clientAddr, &addrLen)) < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));

        while (TRUE)
        {
            memset(buffer, 0, sizeof(buffer));
            if (recv(clientSock, buffer, MAX, 0) <= 0)
            {
                printf("Client disconnected\n");
                close(clientSock);
                break;
            }

            printf("Received message: %s\n", buffer);

            if (send(clientSock, buffer, strlen(buffer), 0) < 0)
            {
                perror("send");
                exit(EXIT_FAILURE);
            }
        }
    }

    close(listenSock);
    return 0;
}