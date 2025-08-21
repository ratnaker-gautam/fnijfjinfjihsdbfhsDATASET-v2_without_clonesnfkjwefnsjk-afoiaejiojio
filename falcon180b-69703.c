//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX 100

void display_menu(int sock);
void send_message(int sock, char message[]);
void receive_message(int sock, char buffer[]);

int main(int argc, char *argv[])
{
    int sock, newsock, portno, clilen, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        printf("socket creation failed\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("bind failed\n");
        exit(0);
    }

    listen(sock, 5);

    clilen = sizeof(cli_addr);

    newsock = accept(sock, (struct sockaddr *)&cli_addr, &clilen);

    if (newsock < 0)
    {
        printf("accept failed\n");
        exit(0);
    }

    send_message(newsock, "Welcome to the server!\n");

    while (1)
    {
        bzero(buffer, sizeof(buffer));

        receive_message(newsock, buffer);

        printf("Received message: %s\n", buffer);

        display_menu(newsock);
    }

    close(newsock);

    return 0;
}

void display_menu(int sock)
{
    char menu[] = "1. Send message\n2. Exit\n";
    send(sock, menu, strlen(menu), 0);
}

void send_message(int sock, char message[])
{
    send(sock, message, strlen(message), 0);
}

void receive_message(int sock, char buffer[])
{
    bzero(buffer, sizeof(buffer));
    recv(sock, buffer, sizeof(buffer), 0);
}