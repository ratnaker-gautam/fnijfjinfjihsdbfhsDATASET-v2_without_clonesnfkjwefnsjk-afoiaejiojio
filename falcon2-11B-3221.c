//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_SOCKETS 10
#define BUFFER_SIZE 1024

int main()
{
    int listen_socket;
    int client_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addr_len = sizeof(struct sockaddr_in);
    int port = 12345;

    char buffer[BUFFER_SIZE];
    char username[BUFFER_SIZE];
    char message[BUFFER_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket < 0)
    {
        printf("Failed to create socket\n");
        return -1;
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(listen_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0)
    {
        printf("Failed to bind socket\n");
        return -1;
    }

    if (listen(listen_socket, MAX_SOCKETS) < 0)
    {
        printf("Failed to listen on socket\n");
        return -1;
    }

    while (1)
    {
        client_socket = accept(listen_socket, (struct sockaddr *) &client_addr, (socklen_t *) &addr_len);
        if (client_socket < 0)
        {
            printf("Failed to accept connection\n");
            continue;
        }

        printf("Connected to %s\n", inet_ntoa(client_addr.sin_addr));

        bzero(buffer, BUFFER_SIZE);
        bzero(username, BUFFER_SIZE);
        bzero(message, BUFFER_SIZE);

        while (1)
        {
            recv(client_socket, buffer, BUFFER_SIZE, 0);
            printf("Received: %s\n", buffer);

            if (strcmp(buffer, "username") == 0)
            {
                bzero(buffer, BUFFER_SIZE);
                recv(client_socket, username, BUFFER_SIZE, 0);
                printf("Username: %s\n", username);
                break;
            }

            if (strcmp(buffer, "quit") == 0)
            {
                break;
            }

            bzero(buffer, BUFFER_SIZE);
            send(client_socket, "Enter your username: ", strlen("Enter your username: "), 0);

            bzero(buffer, BUFFER_SIZE);
            send(client_socket, "Message: ", strlen("Message: "), 0);

            bzero(message, BUFFER_SIZE);
            recv(client_socket, message, BUFFER_SIZE, 0);
            printf("Message: %s\n", message);
            break;
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}