//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define BUFFER_SIZE 1024
#define PORT 8080

void error_handling(char* message);

int main(int argc, char* argv[])
{
    int sockfd, new_socket;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
        error_handling("Error: Failed to create socket");

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        error_handling("Error: Failed to set socket options");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("Error: Failed to bind socket");

    if (listen(sockfd, 5) < 0)
        error_handling("Error: Failed to listen on socket");

    printf("Server is running on port %d\n", PORT);

    while (1)
    {
        new_socket = accept(sockfd, (struct sockaddr*)&cli_addr, sizeof(cli_addr));

        if (new_socket < 0)
            error_handling("Error: Failed to accept connection");

        printf("Client connected with IP address %s and port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1)
        {
            bzero(buffer, BUFFER_SIZE);

            if (recv(new_socket, buffer, BUFFER_SIZE, 0) <= 0)
            {
                printf("Client disconnected\n");
                close(new_socket);
                break;
            }

            printf("Received message: %s", buffer);

            if (send(new_socket, buffer, strlen(buffer), 0) < 0)
                error_handling("Error: Failed to send message");
        }
    }

    close(sockfd);
    return 0;
}

void error_handling(char* message)
{
    perror(message);
    exit(1);
}