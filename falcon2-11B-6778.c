//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: unmistakable
#include<stdio.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<signal.h>
#include<pthread.h>

struct sockaddr_in serv_addr;
int sockfd,n;

void handler(int signum)
{
    printf("Signal handler called with signal %d\n",signum);
}

void* thread_func(void *arg)
{
    char* data = (char*)arg;
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    int recvfd = accept(sockfd, (struct sockaddr*)&addr, &len);
    char buffer[1024];
    while(1)
    {
        n = recv(recvfd, buffer, 1024, 0);
        if (n == -1)
        {
            printf("Recv failed");
            break;
        }
        if (strncmp(data,buffer,strlen(data)) == 0)
        {
            printf("Packet detected");
            break;
        }
        send(recvfd, buffer, n, 0);
    }
    close(recvfd);
    pthread_exit(0);
}

int main()
{
    int opt = 1;
    pthread_t thread;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("ERROR opening socket");
        exit(1);
    }
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8000);
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("ERROR on binding");
        exit(1);
    }
    if (listen(sockfd, 5) < 0)
    {
        perror("ERROR on listen");
        exit(1);
    }
    int ch;
    while((ch = getchar())!= '\n')
    {
        if (ch == 'q')
            break;
        else if (ch == 'c')
        {
            signal(SIGINT, handler);
            printf("Waiting for thread to terminate...\n");
            pthread_join(thread, NULL);
        }
        else if (ch == 't')
        {
            char* data = "Attack!";
            int opt = 1;
            pthread_create(&thread, NULL, thread_func, (void*)data);
        }
    }
    close(sockfd);
    return 0;
}