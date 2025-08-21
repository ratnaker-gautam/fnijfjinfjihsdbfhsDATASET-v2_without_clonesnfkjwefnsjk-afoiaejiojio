//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024
#define MAX_CLIENTS 5

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char client_ip[INET_ADDRSTRLEN];
    char buf[BUF_SIZE];
    int i;

    /* Create socket */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    /* Initialize server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    /* Bind and listen */
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(server_fd, MAX_CLIENTS) < 0)
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    /* Accept clients */
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        /* Get client IP address */
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Client %s connected.\n", client_ip);

        /* Receive data from client */
        recv(client_fd, buf, BUF_SIZE, 0);

        /* Check for suspicious behavior */
        if (strstr(buf, "malicious") != NULL)
        {
            printf("Suspicious activity detected.\n");
            send(client_fd, "You are blocked.", 15, 0);
            close(client_fd);
        }
        else
        {
            printf("Safe request received.\n");
            send(client_fd, "Welcome.", 8, 0);
            close(client_fd);
        }
    }

    return 0;
}