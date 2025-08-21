//Falcon-180B DATASET v1.0 Category: Networking ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <time.h>

#define BUF_SIZE 1024
#define PORT 8080

int main()
{
    int sockfd, new_socket;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int addrlen = sizeof(cli_addr);
    int bytes_received;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1)
    {
        new_socket = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

        if (new_socket < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        send(new_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        while (1)
        {
            bzero(buffer, BUF_SIZE);
            bytes_received = recv(new_socket, buffer, BUF_SIZE, 0);

            if (bytes_received <= 0)
            {
                printf("Connection closed by client\n");
                break;
            }

            buffer[bytes_received] = '\0';
            printf("Received message: %s\n", buffer);

            send(new_socket, buffer, strlen(buffer), 0);
        }

        close(new_socket);
    }

    return 0;
}