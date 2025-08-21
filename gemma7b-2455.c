//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: all-encompassing
#include <stdio.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>

int main()
{
    int sockfd, newsockfd, port, clilen;
    char buffer[1024];
    struct sockaddr_in servaddr, cliaddr;

    // Define the port number
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));

    // Bind the socket to the port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Listen for clients
    listen(sockfd, &clilen);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);

    // Send a welcome message to the client
    write(newsockfd, "Welcome to the server!", 20);

    // Receive a message from the client
    read(newsockfd, buffer, 1024);

    // Print the message to the console
    printf("Client: %s\n", buffer);

    // Send a response to the client
    write(newsockfd, "Hello, client!", 16);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}