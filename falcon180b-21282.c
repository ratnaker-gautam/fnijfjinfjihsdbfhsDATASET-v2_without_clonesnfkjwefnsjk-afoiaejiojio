//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TRUE    1
#define FALSE   0
#define PORT    8080
#define BUFFER_SIZE 1024

char *ip = "127.0.0.1";
int sock;
struct sockaddr_in server_addr;

void error_handling(char *message);

int main()
{
    int opt = TRUE;
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == 0)
    {
        error_handling("socket failed");
        exit(1);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)))
    {
        error_handling("setsockopt");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        error_handling("connect failed");
        exit(1);
    }

    while (TRUE)
    {
        memset(buffer, 0, BUFFER_SIZE);
        fgets(buffer, BUFFER_SIZE, stdin);
        send(sock, buffer, strlen(buffer), 0);

        if (strcmp(buffer, "exit") == 0)
        {
            break;
        }

        bzero(buffer, BUFFER_SIZE);
        recv(sock, buffer, BUFFER_SIZE, 0);
        printf("Received message: %s\n", buffer);
    }

    close(sock);
    exit(0);
}

void error_handling(char *message)
{
    perror(message);
    exit(1);
}