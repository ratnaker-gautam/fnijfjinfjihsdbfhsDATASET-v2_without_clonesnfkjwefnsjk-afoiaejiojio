//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_THREADS 100
#define BUFFER_SIZE 1024
#define PORT_NUMBER "80"
#define IP_ADDRESS "127.0.0.1"

int sock;
struct sockaddr_in server_addr;
int port;

void *thread_func(void *param)
{
    int thread_id = *(int *)param;
    char *ip_address = inet_ntoa(*(struct in_addr *)&server_addr.sin_addr);
    printf("Thread %d is scanning %s:%d\n", thread_id, ip_address, port);
    close(sock);
    return NULL;
}

int main()
{
    pthread_t threads[MAX_THREADS];
    int thread_id = 0;
    int i = 0;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        printf("Error creating socket\n");
        exit(0);
    }

    if (inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr) <= 0)
    {
        printf("Invalid IP address\n");
        exit(0);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT_NUMBER));

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error connecting to server\n");
        exit(0);
    }

    for (i = 0; i < MAX_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, thread_func, (void *)&thread_id);
        thread_id++;
    }

    for (i = 0; i < MAX_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    close(sock);
    return 0;
}