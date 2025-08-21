//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_COMMAND_LENGTH 1024

int main(int argc, char *argv[])
{
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[MAX_COMMAND_LENGTH];
    char recv_buffer[4096];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == 0)
    {
        printf("socket creation failed\n");
        exit(0);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("192.168.0.1");
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("connection failed\n");
        exit(0);
    }

    printf("Connected to FTP server.\n");

    while (1)
    {
        printf("Enter command: ");
        fgets(send_buffer, MAX_COMMAND_LENGTH, stdin);

        n = send(sockfd, send_buffer, strlen(send_buffer), 0);

        if (n < 0)
        {
            printf("send failed\n");
            exit(0);
        }

        memset(recv_buffer, '0', sizeof(recv_buffer));

        n = recv(sockfd, recv_buffer, sizeof(recv_buffer), 0);

        if (n < 0)
        {
            printf("recv failed\n");
            exit(0);
        }

        printf("Server response: %s\n", recv_buffer);
    }

    close(sockfd);

    return 0;
}