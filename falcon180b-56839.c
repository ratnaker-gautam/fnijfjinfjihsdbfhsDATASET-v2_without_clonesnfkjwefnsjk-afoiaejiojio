//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <pthread.h>

#define PORT 8080

int sock = 0;
struct sockaddr_in server_addr;

void *thread_func(void *param)
{
    char buffer[1024];
    int bytes_received;
    while (1)
    {
        memset(buffer, 0, 1024);
        bytes_received = recv(sock, buffer, 1024, 0);
        if (bytes_received <= 0)
        {
            break;
        }
        printf("Received data: %s\n", buffer);
    }
    return 0;
}

int main()
{
    int opt = 1;
    int addrlen = sizeof(server_addr);
    char *ip = "127.0.0.1";
    int port = 8080;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, addrlen);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread_func, NULL);

    while (1)
    {
        char buffer[1024];
        int bytes_sent = send(sock, buffer, strlen(buffer), 0);
        if (bytes_sent <= 0)
        {
            break;
        }
        usleep(100000);
    }

    close(sock);
    return 0;
}