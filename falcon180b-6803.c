//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define PORT 8888
#define MAX 1024
#define BACKLOG 10

int g_client_socket;
int g_server_socket;

void *thread_routine(void *arg);

int main(int argc, char *argv[])
{
    int opt = TRUE;
    int addrlen = sizeof(struct sockaddr_in);
    int newsockfd;
    int activity;
    char buffer[MAX];
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    pthread_t thread_id;

    // create socket
    if ((g_server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // set options on the socket
    if (setsockopt(g_server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // fill server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // bind the server socket
    if (bind(g_server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr))<0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for connections
    if (listen(g_server_socket, BACKLOG)<0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while(TRUE)
    {
        // accept a connection
        if ((newsockfd = accept(g_server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen))<0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // start a thread to handle the connection
        if (pthread_create(&thread_id, NULL, thread_routine, (void*)&newsockfd)<0)
        {
            perror("thread_create");
            exit(EXIT_FAILURE);
        }
    }

    close(g_server_socket);
    return 0;
}

void *thread_routine(void *arg)
{
    int sockfd = *((int*)arg);
    char buffer[MAX];
    int bytes_received;

    // receive data from client
    while((bytes_received = recv(sockfd, buffer, MAX, 0))>0)
    {
        // send data back to client
        if (send(sockfd, buffer, bytes_received, 0)<0)
        {
            perror("send");
            exit(EXIT_FAILURE);
        }
    }

    // close socket
    close(sockfd);

    return NULL;
}