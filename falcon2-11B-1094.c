//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main()
{
    int server_fd, new_socket, bytes_read;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    if (listen(server_fd, 5) < 0)
    {
        perror("listen");
        exit(1);
    }

    while (1)
    {
        new_socket = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &bytes_read);

        if (new_socket < 0)
        {
            perror("accept");
            exit(1);
        }

        if (inet_ntop(AF_INET, &client_addr.sin_addr, buffer, sizeof(buffer)) == NULL)
        {
            printf("Error: Cannot get client IP address\n");
            continue;
        }

        if (strstr(buffer, "attacker")!= NULL)
        {
            close(new_socket);
            printf("Blocking IP: %s\n", buffer);
            exit(1);
        }

        if (recv(new_socket, buffer, sizeof(buffer), 0) < 0)
        {
            perror("recv");
            exit(1);
        }

        if (send(new_socket, buffer, sizeof(buffer), 0) < 0)
        {
            perror("send");
            exit(1);
        }

        close(new_socket);
    }

    return 0;
}