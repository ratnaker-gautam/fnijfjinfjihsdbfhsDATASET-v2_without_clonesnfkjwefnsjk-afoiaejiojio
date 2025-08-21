//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define SERVER_NAME "localhost"
#define SERVER_PORT 8080

int main()
{
    int sockfd, connfd, n, status;
    char recv_data[1024], send_data[1024];
    struct sockaddr_in server_addr, client_addr;
    
    // Open a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd == -1)
    {
        perror("Error opening socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    connfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (connfd == -1)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    sprintf(send_data, "Greetings, traveler! The server is alive and well.");
    send(connfd, send_data, sizeof(send_data), 0);

    // Receive a message from the client
    n = recv(connfd, recv_data, sizeof(recv_data), 0);
    if (n > 0)
    {
        // Print the client's message
        printf("Client: %s\n", recv_data);
    }

    // Close the connection
    close(connfd);
    close(sockfd);

    return 0;
}