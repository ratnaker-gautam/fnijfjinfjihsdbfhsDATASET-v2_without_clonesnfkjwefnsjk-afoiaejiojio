//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>

#define SERVER "127.0.0.1"
#define PORT 25
#define BUFFER_SIZE 1024

void send_command(int sock, char *cmd)
{
    char buffer[BUFFER_SIZE];
    strcpy(buffer, cmd);
    strcat(buffer, "\r\n");
    send(sock, buffer, strlen(buffer), 0);
}

int main()
{
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error connecting to server\n");
        exit(1);
    }

    send_command(sock, "EHLO localhost\r\n");

    while (1)
    {
        bzero(buffer, BUFFER_SIZE);
        if (recv(sock, buffer, BUFFER_SIZE, 0) == 0)
        {
            printf("Disconnected from server\n");
            break;
        }
        printf("Received: %s", buffer);
    }

    close(sock);
    return 0;
}