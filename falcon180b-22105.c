//Falcon-180B DATASET v1.0 Category: Networking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX 1000
#define PORT 8080
#define SA struct sockaddr

int sock;
int newsock;
int connfd;
int addrlen;
char buffer[MAX];

void *thread(void *arg)
{
    char *message = (char *) arg;
    send(connfd, message, strlen(message), 0);
    close(connfd);
}

void accept_request(int listenfd)
{
    while(1)
    {
        addrlen = sizeof(SA);
        newsock = accept(listenfd, (SA *)NULL, (socklen_t*)&addrlen);
        if(newsock < 0)
        {
            printf("\n Error on accept");
            exit(1);
        }
        printf("\n Connection accepted");
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread, (void *)buffer);
        pthread_join(thread_id, NULL);
    }
}

int main()
{
    int listenfd, opt = 1;
    struct sockaddr_in servaddr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0)
    {
        printf("\n Socket creation failed");
        exit(1);
    }

    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if(bind(sock, (SA *)&servaddr, sizeof(servaddr))<0)
    {
        printf("\n Bind failed");
        exit(1);
    }

    if(listen(sock, 5) < 0)
    {
        printf("\n Listen failed");
        exit(1);
    }

    printf("\n Server is listening on port %d", PORT);

    accept_request(sock);

    return 0;
}