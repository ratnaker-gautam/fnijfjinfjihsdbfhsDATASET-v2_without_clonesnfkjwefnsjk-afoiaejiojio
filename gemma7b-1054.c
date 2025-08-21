//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    // Define a TCP socket
    int sockfd;
    struct sockaddr_in server_addr;

    // Bind the socket to a specific port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    server_addr.sin_port = htons(8080);
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sockfd, 1);

    // Accept a client connection
    int clientfd;
    struct sockaddr_in client_addr;
    clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

    // Send a welcome message to the client
    char welcome_message[] = "Welcome to the happy web server!";
    send(clientfd, welcome_message, strlen(welcome_message), 0);

    // Receive data from the client
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received = recv(clientfd, buffer, MAX_BUFFER_SIZE, 0);

    // Print the data received from the client
    printf("Received: %s", buffer);

    // Send a response to the client
    char response[MAX_BUFFER_SIZE];
    sprintf(response, "Hello, %s!", buffer);
    send(clientfd, response, strlen(response), 0);

    // Close the client connection
    close(clientfd);

    // Close the server socket
    close(sockfd);

    return 0;
}