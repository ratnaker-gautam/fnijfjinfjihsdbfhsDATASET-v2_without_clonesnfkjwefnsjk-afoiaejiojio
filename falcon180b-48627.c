//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[])
{
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int opt = 1;
    char buf[MAX];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    if(listenfd < 0)
    {
        printf("\n Error : Can't create socket ");
        exit(0);
    }

    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, (char *)&opt, sizeof(opt));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if(bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr))<0)
    {
        printf("\n Error : Can't bind ");
        exit(0);
    }

    if(listen(listenfd, 5) < 0)
    {
        printf("\n Error : Can't listen ");
        exit(0);
    }

    printf("\n Server is listening on port %d \n", PORT);

    while(1)
    {
        memset(buf, 0, sizeof(buf));
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr));

        if(connfd < 0)
        {
            printf("\n Error : Can't accept ");
            exit(0);
        }

        printf("\n Connection accepted from %s:%d \n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        send(connfd, "Happy Programming", strlen("Happy Programming"), 0);
    }

    close(connfd);
    close(listenfd);

    return 0;
}