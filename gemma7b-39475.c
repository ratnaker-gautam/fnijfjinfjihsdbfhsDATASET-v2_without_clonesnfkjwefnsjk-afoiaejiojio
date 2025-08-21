//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "localhost"

int main()
{
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 10);

    // Accept a client connection
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

    // Send a welcome message to the client
    char welcome_msg[] = "Welcome to the server!";
    send(client_sockfd, welcome_msg, sizeof(welcome_msg), 0);

    // Receive data from the client
    char client_msg[1024];
    int bytes_received = recv(client_sockfd, client_msg, 1024, 0);

    // Print the client's message
    printf("Client: %s\n", client_msg);

    // Close the client socket
    close(client_sockfd);

    // Close the server socket
    close(sockfd);

    return 0;
}