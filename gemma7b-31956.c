//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
    // Building the server socket
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Socket error");
        exit(1);
    }

    // Binding the server socket to a port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind error");
        exit(1);
    }

    // Listening for client connections
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    while (1)
    {
        // Accepting client connections
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd < 0)
        {
            perror("Accept error");
            continue;
        }

        // Sending a welcome message to the client
        char message[] = "Welcome to the server!";
        send(client_sockfd, message, sizeof(message), 0);

        // Closing the client socket
        close(client_sockfd);
    }

    // Closing the server socket
    close(sockfd);

    return 0;
}