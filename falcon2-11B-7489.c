//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int server_socket, client_socket, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    if (socket(AF_INET, SOCK_STREAM, 0) < 0)
    {
        printf("socket creation error\n");
        return 1;
    }

    portno = 12345;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    bzero((char *) &serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(server_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("bind failed\n");
        return 1;
    }

    if (listen(server_socket, 5) < 0)
    {
        printf("listen failed\n");
        return 1;
    }

    int client_socket_fd;
    socklen_t client_size;
    char buf[1024];

    while (1)
    {
        client_size = sizeof(cli_addr);
        client_socket_fd = accept(server_socket, (struct sockaddr *) &cli_addr, &client_size);
        if (client_socket_fd < 0)
        {
            printf("accept failed\n");
            return 1;
        }

        if (read(client_socket_fd, buf, sizeof(buf)) < 0)
        {
            printf("read failed\n");
            return 1;
        }

        printf("Received message: %s\n", buf);

        write(client_socket_fd, "Hello from server!", strlen("Hello from server!"));

        close(client_socket_fd);
    }

    close(server_socket);
    return 0;
}