//Code Llama-13B DATASET v1.0 Category: System administration ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <string.h>

#define PORT 8080
#define BACKLOG 10

void sigchld_handler(int s)
{
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];
    int n;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_fd, BACKLOG) < 0)
    {
        perror("listen failed");
        exit(1);
    }

    signal(SIGCHLD, sigchld_handler);

    while (1)
    {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0)
        {
            perror("accept failed");
            exit(1);
        }

        printf("Got connection from %s\n", inet_ntoa(client_addr.sin_addr));

        n = read(client_fd, buffer, 255);
        if (n < 0)
        {
            perror("read failed");
            exit(1);
        }

        printf("Message from client: %s\n", buffer);

        n = write(client_fd, "I got your message", 18);
        if (n < 0)
        {
            perror("write failed");
            exit(1);
        }

        close(client_fd);
    }

    return 0;
}