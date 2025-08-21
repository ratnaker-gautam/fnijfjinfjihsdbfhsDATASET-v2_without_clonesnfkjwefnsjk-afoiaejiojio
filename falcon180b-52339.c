//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"

int main()
{
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char send_buffer[MAX];
    char recv_buffer[MAX];

    while(1)
    {
        printf("Enter message to send: ");
        fgets(send_buffer, MAX, stdin);
        int bytes_sent = send(server_socket, send_buffer, strlen(send_buffer), 0);

        if(bytes_sent <= 0)
        {
            printf("Error sending message\n");
            break;
        }

        int bytes_recv = recv(server_socket, recv_buffer, MAX, 0);

        if(bytes_recv <= 0)
        {
            printf("Error receiving message\n");
            break;
        }

        printf("Message received: %s\n", recv_buffer);
    }

    close(server_socket);
    return 0;
}