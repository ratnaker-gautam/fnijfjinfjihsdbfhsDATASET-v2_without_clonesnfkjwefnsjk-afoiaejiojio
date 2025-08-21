//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include <pthread.h>

int g_client_socket = -1;
int g_server_socket = -1;
char g_buffer[1024];

void *client_thread(void *param)
{
    int client_socket = (int)param;

    while (1)
    {
        memset(g_buffer, 0, sizeof(g_buffer));
        int bytes_received = recv(client_socket, g_buffer, sizeof(g_buffer), 0);

        if (bytes_received <= 0)
        {
            break;
        }

        printf("Client said: %s\n", g_buffer);
    }

    close(client_socket);
    return NULL;
}

void *server_thread(void *param)
{
    int server_socket = (int)param;

    while (1)
    {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1)
        {
            printf("Error accepting connection\n");
            continue;
        }

        printf("New client connected\n");

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, client_thread, (void *)client_socket);
    }

    close(server_socket);
    return NULL;
}

int main()
{
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1)
    {
        printf("Error creating socket\n");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        return -1;
    }

    if (listen(server_socket, 10) == -1)
    {
        printf("Error listening on socket\n");
        return -1;
    }

    printf("Server started on port 8080\n");

    pthread_t server_thread_id;
    pthread_create(&server_thread_id, NULL, server_thread, (void *)server_socket);

    while (1)
    {
        sleep(1);
    }

    return 0;
}