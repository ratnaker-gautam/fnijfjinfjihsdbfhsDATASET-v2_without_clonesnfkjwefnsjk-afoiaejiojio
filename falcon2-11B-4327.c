//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>

#define MAX_CLIENTS 5

int main(int argc, char **argv)
{
    struct sockaddr_in server_address;
    int server_socket;
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_size;
    char hostname[100];
    char message[1000];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8000);

    bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));

    listen(server_socket, MAX_CLIENTS);

    while (1)
    {
        client_size = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_size);

        printf("Accepted connection from: %s\n", inet_ntoa(client_address.sin_addr));

        while (1)
        {
            recv(client_socket, message, sizeof(message), 0);

            printf("Message received: %s\n", message);

            send(client_socket, "Message received!\n", strlen("Message received!\n"), 0);
        }

        close(client_socket);
    }

    return 0;
}