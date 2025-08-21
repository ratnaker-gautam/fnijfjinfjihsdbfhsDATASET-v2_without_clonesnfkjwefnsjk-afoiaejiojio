//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void recv_msg(int sock);
void send_msg(int sock, char *msg);
void process_msg(int sock, char *msg);
void recursive_listen(int sock);

int main(void)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    recursive_listen(sock);

    close(sock);
    return 0;
}

void recursive_listen(int sock)
{
    char buffer[1024];
    int bytes_recvd = recv(sock, buffer, 1024, 0);
    if (bytes_recvd < 0)
    {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    if (bytes_recvd > 0)
    {
        process_msg(sock, buffer);
        recursive_listen(sock);
    }
}

void process_msg(int sock, char *msg)
{
    char *ptr = strtok(msg, " ");
    while (ptr != NULL)
    {
        send_msg(sock, ptr);
        ptr = strtok(NULL, " ");
    }
}

void send_msg(int sock, char *msg)
{
    send(sock, msg, strlen(msg), 0);
}