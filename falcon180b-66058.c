//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <pthread.h>
#include <errno.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1024
#define PORT_RANGE_MIN 1
#define PORT_RANGE_MAX 65535

int port_range[2] = {PORT_RANGE_MIN, PORT_RANGE_MAX};
char target_ip[16] = "127.0.0.1";

void *thread_function(void *arg)
{
    int thread_id = *((int *) arg);
    int port = port_range[0] + thread_id * (port_range[1] - port_range[0]) / MAX_THREADS;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        printf("Error: Failed to create socket\n");
        return NULL;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, target_ip, &server_addr.sin_addr);

    int connect_result = connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr));
    if (connect_result == -1)
    {
        printf("Port %d: Closed\n", port);
    }
    else
    {
        printf("Port %d: Open\n", port);
        close(sock);
    }

    return NULL;
}

int main()
{
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++)
    {
        thread_ids[i] = i * (port_range[1] - port_range[0]) / MAX_THREADS + port_range[0];
        pthread_create(&threads[i], NULL, thread_function, (void *) &thread_ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}