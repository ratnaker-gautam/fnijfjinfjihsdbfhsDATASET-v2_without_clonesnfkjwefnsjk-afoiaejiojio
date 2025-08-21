//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 21
#define SERVER "localhost"
#define USER "anonymous"
#define PASSWORD ""
#define MAX_COMMAND_LENGTH 1024
#define BUFFER_SIZE 1024

int main(int argc, char* argv[])
{
    int sockfd;
    struct sockaddr_in servaddr;
    char sendbuffer[BUFFER_SIZE];
    char recvbuffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1)
    {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1)
    {
        printf("Enter command (quit to exit): ");
        fgets(sendbuffer, BUFFER_SIZE, stdin);
        sendbuffer[strcspn(sendbuffer, "\n")] = 0;

        if (strcmp(sendbuffer, "quit") == 0)
        {
            break;
        }

        send(sockfd, sendbuffer, strlen(sendbuffer), 0);

        memset(recvbuffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sockfd, recvbuffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0)
        {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("%s", recvbuffer);
    }

    close(sockfd);
    return 0;
}