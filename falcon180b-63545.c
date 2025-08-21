//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_LINE_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[MAX_LINE_SIZE];
    int numbytes;

    if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, BACKLOG) < 0)
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE)
    {
        client_len = sizeof(client_addr);
        if ((client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len)) < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected with IP address %s and port number %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE)
        {
            memset(buffer, 0, MAX_LINE_SIZE);
            if ((numbytes = recv(client_sock, buffer, MAX_LINE_SIZE, 0)) <= 0)
            {
                if (numbytes == 0)
                {
                    printf("Client disconnected\n");
                }
                else
                {
                    perror("recv failed");
                }
                break;
            }

            printf("Client sent message: %s\n", buffer);

            if (send(client_sock, buffer, strlen(buffer), 0) < 0)
            {
                perror("send failed");
            }
        }

        close(client_sock);
    }

    close(listen_sock);

    return 0;
}