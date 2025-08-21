//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>

#define PORT 21
#define BUFFSIZE 1024

int main(int argc, char *argv[])
{
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFSIZE];
    char recv_buffer[BUFFSIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("Error in socket creation\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error in connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1)
    {
        printf("Enter the command: ");
        fgets(send_buffer, BUFFSIZE, stdin);

        send(sockfd, send_buffer, strlen(send_buffer), 0);

        memset(recv_buffer, 0, BUFFSIZE);

        n = recv(sockfd, recv_buffer, BUFFSIZE, 0);

        if (n <= 0)
        {
            printf("Error in receiving data\n");
            exit(1);
        }

        printf("Received from server: %s", recv_buffer);
    }

    close(sockfd);

    return 0;
}