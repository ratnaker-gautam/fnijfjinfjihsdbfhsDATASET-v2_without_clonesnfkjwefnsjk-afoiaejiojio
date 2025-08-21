//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10

void error(char *message)
{
    perror(message);
    exit(1);
}

int create_socket(int port)
{
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("socket failed");
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("bind failed");
    }

    return sockfd;
}

int accept_connection(int sockfd)
{
    int new_socket;
    struct sockaddr_in cli_addr;
    socklen_t clilen;

    clilen = sizeof(cli_addr);
    new_socket = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (new_socket < 0) {
        error("accept failed");
    }

    return new_socket;
}

void handle_client(int client_socket)
{
    char buffer[1024];
    send(client_socket, "Welcome to the server!\r\n", strlen("Welcome to the server!\r\n"), 0);

    while (TRUE) {
        bzero(buffer, sizeof(buffer));
        recv(client_socket, buffer, sizeof(buffer), 0);
        send(client_socket, buffer, strlen(buffer), 0);
    }
}

int main(int argc, char *argv[])
{
    int sockfd, new_socket;

    sockfd = create_socket(PORT);

    while (TRUE) {
        new_socket = accept_connection(sockfd);
        handle_client(new_socket);
        close(new_socket);
    }

    return 0;
}