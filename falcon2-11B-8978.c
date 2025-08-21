//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFERSIZE 1024

int main()
{
    int server_fd, new_socket, valread;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFERSIZE];
    int i, j;
    int is_connected;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    is_connected = 1;
    while (is_connected)
    {
        new_socket = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&valread);
        if (new_socket < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection from %s on port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        for (i = 0; i < BUFFERSIZE; i++)
        {
            buffer[i] = 0;
        }

        while ((valread = recv(new_socket, buffer, BUFFERSIZE, 0)) > 0)
        {
            printf("Received: %s\n", buffer);
            printf("Sending: <html><body><h1>Welcome to my website!</h1></body></html>\n");
            send(new_socket, buffer, valread, 0);
        }

        if (valread == 0)
        {
            printf("Connection closed\n");
            close(new_socket);
        }
        else
        {
            perror("recv");
            exit(EXIT_FAILURE);
        }
    }

    close(server_fd);
    return 0;
}