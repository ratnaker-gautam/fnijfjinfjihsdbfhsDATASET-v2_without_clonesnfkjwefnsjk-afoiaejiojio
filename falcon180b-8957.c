//Falcon-180B DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define PORT 8080

int sockfd, new_socket[MAX_CLIENTS], addrlen;
struct sockaddr_in serv_addr, cli_addr[MAX_CLIENTS];
char buffer[BUFFER_SIZE];

void *thread_func(void *arg)
{
    int client_socket = *(int *) arg;
    char *message = "Welcome to the chat server\n";

    send(client_socket, message, strlen(message), 0);

    while (1)
    {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0)
        {
            close(client_socket);
            break;
        }

        send(client_socket, buffer, strlen(buffer), 0);
    }

    close(client_socket);
    return NULL;
}

int main()
{
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, MAX_CLIENTS);

    while (1)
    {
        addrlen = sizeof(cli_addr[0]);
        new_socket[0] = accept(sockfd, (struct sockaddr *)&cli_addr[0], &addrlen);

        if (new_socket[0] < 0)
        {
            continue;
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread_func, (void *)&new_socket[0]);
    }

    return 0;
}