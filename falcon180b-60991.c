//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10

void error(char *msg)
{
    perror(msg);
    exit(0);
}

int main()
{
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int opt = 1;
    int addrlen = sizeof(cliaddr);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1)
        error("socket failed");

    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
        error("setsockopt");

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
        error("bind failed");

    if (listen(listenfd, BACKLOG) < 0)
        error("listen");

    while (1)
    {
        if ((connfd = accept(listenfd, (struct sockaddr *)&cliaddr, (socklen_t*)&addrlen)) < 0)
            error("accept");

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        if (recv(connfd, buffer, sizeof(buffer), 0) <= 0)
            error("recv");

        printf("Received message: %s\n", buffer);

        if (send(connfd, "Message received", sizeof("Message received"), 0)!= sizeof("Message received"))
            error("send");

        close(connfd);
    }

    return 0;
}