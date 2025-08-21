//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <time.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024
#define TRUE 1
#define FALSE 0

int main(int argc, char *argv[])
{
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    time_t start_time, end_time;
    double elapsed_time;

    if(argc!= 2)
    {
        printf("Usage: %s <server_ip>\n", argv[0]);
        exit(1);
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if(connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error connecting to server\n");
        exit(1);
    }

    while(TRUE)
    {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_received = recv(server_socket, buffer, BUFFER_SIZE, 0);
        if(bytes_received <= 0)
        {
            printf("Disconnected from server\n");
            break;
        }
        printf("Received message: %s", buffer);
    }

    close(server_socket);
    return 0;
}