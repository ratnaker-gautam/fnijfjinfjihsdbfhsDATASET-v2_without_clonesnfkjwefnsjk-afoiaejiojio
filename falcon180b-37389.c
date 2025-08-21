//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define TRUE   1
#define FALSE  0
#define BACKLOG 5
#define BUFF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    int opt = TRUE;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[BUFF_SIZE];
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"
                      "<html>\r\n"
                      "<head>\r\n"
                      "<title>Happy Web Server</title>\r\n"
                      "</head>\r\n"
                      "<body>\r\n"
                      "<h1>Welcome to the Happy Web Server!</h1>\r\n"
                      "<p>We hope you have a great day!</p>\r\n"
                      "</body>\r\n"
                      "</html>";

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, BACKLOG) == -1)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE)
    {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_fd == -1)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(conn_fd, message, strlen(message), 0);
        close(conn_fd);
    }

    return 0;
}