//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: multiplayer
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<pthread.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_REQUEST_SIZE 1024
#define NUM_THREADS 10

struct request_info{
    int sockfd;
    char request[MAX_REQUEST_SIZE];
};

void *handle_client_request(void *arg){
    struct request_info *request_info = (struct request_info *)arg;
    char response[MAX_REQUEST_SIZE];
    strcpy(response, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n");
    send(request_info->sockfd, response, strlen(response), 0);
    close(request_info->sockfd);
    free(request_info);
}

int main(){
    int server_sockfd, client_sockfd, addrlen, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char *ip = "127.0.0.1";
    int port = PORT;
    int opt = 1;
    pthread_t thread_id[NUM_THREADS];
    int i;

    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_sockfd == -1){
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(ip);
    server_addr.sin_port = htons(port);

    if(bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1){
        printf("Error binding socket\n");
        exit(1);
    }

    if(listen(server_sockfd, BACKLOG) == -1){
        printf("Error listening on socket\n");
        exit(1);
    }

    while(1){
        addrlen = sizeof(client_addr);
        new_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &addrlen);
        if(new_sockfd == -1){
            printf("Error accepting connection\n");
            exit(1);
        }

        for(i=0;i<NUM_THREADS;i++){
            if(pthread_create(&thread_id[i], NULL, handle_client_request, (void *)&(client_addr))!= 0){
                printf("Error creating thread\n");
                exit(1);
            }
        }
    }

    return 0;
}