//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BACKLOG 5
#define BUF_SIZE 1024

/*
 * This function echoes the message sent by the client back to the client.
 */
void echo(int client_fd)
{
    char buf[BUF_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_fd, buf, BUF_SIZE)) > 0)
    {
        write(client_fd, buf, bytes_read);
    }
}

/*
 * This function is the main event loop for the web server.
 */
void serve(int server_fd)
{
    int client_fd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;

    while (1)
    {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd < 0)
        {
            perror("accept");
            continue;
        }
        echo(client_fd);
        close(client_fd);
    }
}

int main()
{
    int server_fd;
    struct sockaddr_in server_addr;

    // Create the server socket.
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket");
        return 1;
    }

    // Set the server address.
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(80);

    // Bind the server socket to the server address.
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections.
    if (listen(server_fd, BACKLOG) < 0)
    {
        perror("listen");
        return 1;
    }

    // Serve incoming connections.
    serve(server_fd);

    return 0;
}