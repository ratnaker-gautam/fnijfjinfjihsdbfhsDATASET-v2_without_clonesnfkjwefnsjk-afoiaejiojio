//Falcon-180B DATASET v1.0 Category: Networking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define MAX 100

int main(int argc, char *argv[])
{
    int listen_sd, conn_sd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    char buffer[MAX];

    // Create socket
    if ((listen_sd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(listen_sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(listen_sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_sd, 5) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE)
    {
        // Accept a connection
        if ((conn_sd = accept(listen_sd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Receive a message from client
        if (recv(conn_sd, buffer, MAX, 0) <= 0)
        {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);

        // Send a message to client
        strcpy(buffer, "Message received");
        if (send(conn_sd, buffer, strlen(buffer), 0) <= 0)
        {
            perror("send");
            exit(EXIT_FAILURE);
        }

        close(conn_sd);
    }

    return 0;
}