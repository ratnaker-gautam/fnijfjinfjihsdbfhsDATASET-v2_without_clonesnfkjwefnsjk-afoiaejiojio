//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[])
{
    int server_socket, client_socket, new_socket, valread, sd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<html><head><title>Welcome</title></head><body><h1>Welcome to the Simple Web Server</h1></body></html>";
    char *home = "./";

    if( (server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(1);
    }

    if( setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)) < 0 )
    {
        perror("setsockopt");
        exit(1);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons( PORT );

    if( bind(server_socket, (struct sockaddr *)&address, sizeof(address))<0)
    {
        perror("bind failed");
        exit(1);
    }

    if( listen(server_socket, MAX_CLIENTS) < 0)
    {
        perror("listen");
        exit(1);
    }

    printf("Server is running on port %d\n", PORT);

    while(1)
    {
        printf("Waiting for connections...\n");
        sd = accept(server_socket, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if( sd < 0 )
        {
            perror("accept");
            exit(1);
        }
        printf("New connection with socket fd %d\n", sd);
        fcntl(sd, F_SETFL, O_NONBLOCK);
        close(sd);
    }

    return 0;
}