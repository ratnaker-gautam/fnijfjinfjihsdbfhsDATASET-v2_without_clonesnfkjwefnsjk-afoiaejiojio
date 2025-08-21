//Falcon-180B DATASET v1.0 Category: Firewall ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define PORT 8080
#define MAX_CONNECTIONS 10

int main()
{
    int server_socket, client_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CONNECTIONS);

    while (1)
    {
        addrlen = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);

        char *ip = inet_ntoa(client_addr.sin_addr);
        printf("Connection from %s on port %d\n", ip, ntohs(client_addr.sin_port));

        while (1)
        {
            memset(buffer, 0, BUF_SIZE);
            recv(client_socket, buffer, BUF_SIZE, 0);

            if (strcmp(buffer, "exit\n") == 0)
            {
                printf("Client disconnected\n");
                break;
            }

            send(client_socket, buffer, strlen(buffer), 0);
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}