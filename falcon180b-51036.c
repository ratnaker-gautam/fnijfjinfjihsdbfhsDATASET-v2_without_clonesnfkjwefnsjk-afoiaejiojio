//Falcon-180B DATASET v1.0 Category: Chat server ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];
    int addrlen;
    int opt = TRUE;

    // create socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_sock == -1)
    {
        printf("socket failed\n");
        return 1;
    }

    // set reuse address option
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    // set up server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // bind to port
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("bind failed\n");
        return 1;
    }

    // listen for connections
    if (listen(listen_sock, BACKLOG) == -1)
    {
        printf("listen failed\n");
        return 1;
    }

    printf("Server listening on port %d\n", PORT);

    while (TRUE)
    {
        // accept incoming connection
        addrlen = sizeof(client_addr);
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &addrlen);

        if (client_sock == -1)
        {
            printf("accept failed\n");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // send welcome message
        send(client_sock, "Welcome to the chat server!\n", strlen("Welcome to the chat server!\n"), 0);

        // receive messages from client
        while (TRUE)
        {
            memset(buffer, 0, BUF_SIZE);
            int bytes_received = recv(client_sock, buffer, BUF_SIZE, 0);

            if (bytes_received <= 0)
            {
                printf("Client disconnected\n");
                break;
            }

            printf("Received message: %s", buffer);

            // broadcast message to all connected clients
            send(client_sock, buffer, strlen(buffer), 0);
        }

        // close client socket
        close(client_sock);
    }

    return 0;
}