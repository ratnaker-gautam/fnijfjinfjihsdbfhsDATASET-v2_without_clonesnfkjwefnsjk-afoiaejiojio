//Falcon-180B DATASET v1.0 Category: Firewall ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 8080
#define BACKLOG 10

int sockfd;
int new_socket;
struct sockaddr_in address;
int opt = 1;
int addrlen = sizeof(address);

void *thread_func(void *arg)
{
    char buffer[1024];
    int bytes_received;

    while(1)
    {
        bytes_received = recv(new_socket, buffer, sizeof(buffer), 0);
        if(bytes_received <= 0)
        {
            break;
        }

        if(buffer[0] == 'a')
        {
            send(new_socket, "ACK", 4, 0);
        }
        else if(buffer[0] == 'd')
        {
            send(new_socket, "DROP", 5, 0);
        }
        else
        {
            send(new_socket, "RES", 4, 0);
        }
    }

    close(new_socket);
    return NULL;
}

void accept_request()
{
    while(1)
    {
        new_socket = accept(sockfd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if(new_socket == -1)
        {
            perror("accept");
            exit(1);
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread_func, (void*)&new_socket);
    }
}

int main()
{
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == -1)
    {
        perror("socket");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr*)&address, sizeof(address));
    listen(sockfd, BACKLOG);

    printf("Firewall listening on port %d\n", PORT);

    accept_request();

    return 0;
}