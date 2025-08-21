//Falcon2-11B DATASET v1.0 Category: Networking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char *argv[])
{
    int server_fd, new_socket, valread, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 3) < 0)
    {
        perror("listen");
        exit(1);
    }

    while (1)
    {
        new_socket = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&n);
        if (new_socket < 0)
        {
            perror("accept");
            exit(1);
        }

        while ((valread = recv(new_socket, buffer, sizeof(buffer), 0)) > 0)
        {
            send(new_socket, buffer, valread, 0);
        }

        close(new_socket);
    }

    close(server_fd);
    return 0;
}