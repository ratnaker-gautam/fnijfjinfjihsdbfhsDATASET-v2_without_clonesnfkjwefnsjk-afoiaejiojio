//Falcon-180B DATASET v1.0 Category: Chat server ; Style: interoperable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

int sockfd,newsockfd,clientlen;
struct sockaddr_in servaddr,cliaddr;
pthread_mutex_t lock;

void *thread(void *socket) {
    char *message = "Welcome to the chat server\n";
    send(*(int *)socket,message,strlen(message),0);
    close(*(int *)socket);
    return NULL;
}

int main() {
    int opt = TRUE;
    int addrlen = sizeof(cliaddr);
    pthread_t thread_id;

    setsockopt(sockfd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

    bind(sockfd,(struct sockaddr *)&servaddr,sizeof(servaddr));

    listen(sockfd,BACKLOG);

    while(TRUE) {
        cliaddr.sin_family = AF_INET;
        cliaddr.sin_addr.s_addr = INADDR_ANY;
        cliaddr.sin_port = htons(PORT);

        newsockfd = accept(sockfd,(struct sockaddr *)&cliaddr,&addrlen);

        if(newsockfd < 0) {
            printf("Error on accept\n");
            exit(1);
        }

        pthread_mutex_lock(&lock);
        pthread_create(&thread_id,NULL,thread,(void *)&newsockfd);
        pthread_mutex_unlock(&lock);
    }

    close(sockfd);
    return 0;
}