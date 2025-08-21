//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: realistic
/*
 * TCP/IP Programming Example
 *
 * This program is a simple server that listens on a specific port
 * for incoming connections and echos back any data that is sent.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080 // port number

int main()
{
    int sock, client_sock, len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket creation failed");
        exit(1);
    }

    // set address of server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // bind address to socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sock, 3) < 0)
    {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1)
    {
        // accept incoming connection
        len = sizeof(client_addr);
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &len);
        if (client_sock < 0)
        {
            perror("accept failed");
            exit(1);
        }

        // receive data from client
        recv(client_sock, buffer, 1024, 0);
        printf("Received from client: %s", buffer);

        // send data back to client
        send(client_sock, buffer, strlen(buffer), 0);

        // close connection
        close(client_sock);
    }

    // close socket
    close(sock);

    return 0;
}