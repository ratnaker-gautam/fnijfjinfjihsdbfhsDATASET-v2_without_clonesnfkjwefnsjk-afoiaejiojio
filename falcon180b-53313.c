//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, bytes_received, valread, sd;
    struct sockaddr_in address;
    char buffer[MAX_LINE];
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n<html>\r\n<head>\r\n<title>Welcome</title>\r\n</head>\r\n<body>\r\n<h1>Welcome to our website!</h1>\r\n</body>\r\n</html>";

    if( (listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if( setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&valread, sizeof(int)) < 0)
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if( bind(listen_socket, (struct sockaddr *)&address, sizeof(address))<0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if( listen(listen_socket, BACKLOG) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while( TRUE )
    {
        if( (sd = accept(listen_socket, (struct sockaddr *)NULL, NULL)) < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(sd, message, strlen(message), 0);
        close(sd);
    }

    return 0;
}