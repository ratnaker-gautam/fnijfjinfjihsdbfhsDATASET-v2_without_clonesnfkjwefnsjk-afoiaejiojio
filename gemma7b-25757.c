//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main()
{
    int listenfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (listenfd == -1)
    {
        perror("Socket error");
        exit(1);
    }

    int clientfd[MAX_CLIENTS] = { -1 };
    char buf[1024];

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        clientfd[i] = accept(listenfd, NULL, NULL);
        if (clientfd[i] == -1)
        {
            perror("Accept error");
            continue;
        }

        printf("Client %d connected.\n", i);

        while (1)
        {
            int recvlen = recv(clientfd[i], buf, 1024, 0);
            if (recvlen == -1)
            {
                perror("Receive error");
                break;
            }

            printf("Client %d: %s\n", i, buf);

            send(clientfd[i], "Hello, client!", 13, 0);
            if (strcmp(buf, "quit") == 0)
            {
                break;
            }
        }

        close(clientfd[i]);
        clientfd[i] = -1;
    }

    close(listenfd);

    return 0;
}