//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PORT 8080
#define BACKLOG 5
#define TRUE 1
#define FALSE 0

int main()
{
    int listen_fd, conn_fd, addrlen;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(listen_fd, BACKLOG);
    printf("Server is listening on port %d\n", PORT);

    while (TRUE)
    {
        addrlen = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_fd < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        pid_t pid = fork();
        if (pid < 0)
        {
            perror("fork");
            exit(EXIT_FAILURE);
        }
        else if (pid == 0)
        {
            close(listen_fd);
            char buffer[1024];
            while (TRUE)
            {
                memset(buffer, 0, sizeof(buffer));
                int bytes_received = recv(conn_fd, buffer, sizeof(buffer), 0);
                if (bytes_received <= 0)
                {
                    break;
                }
                printf("%s", buffer);
            }
            close(conn_fd);
            exit(EXIT_SUCCESS);
        }
        else
        {
            close(conn_fd);
        }
    }

    close(listen_fd);
    return 0;
}