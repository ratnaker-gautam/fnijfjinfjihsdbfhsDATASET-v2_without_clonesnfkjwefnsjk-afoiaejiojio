//GEMINI-pro DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Socket creation
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Server address initialization
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Binding the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Socket binding failed");
        exit(EXIT_FAILURE);
    }

    // Listening on the socket for incoming connections
    if (listen(sockfd, 5) < 0)
    {
        perror("Socket listening failed");
        exit(EXIT_FAILURE);
    }

    // Accepting incoming connection requests
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("Socket accept failed");
        exit(EXIT_FAILURE);
    }

    // Sending a welcome message to the client
    char *message = "Welcome to the server!\n";
    if (send(newsockfd, message, strlen(message), 0) < 0)
    {
        perror("Socket send failed");
        exit(EXIT_FAILURE);
    }

    // Receiving a message from the client
    char buffer[256];
    if (recv(newsockfd, buffer, sizeof(buffer), 0) < 0)
    {
        perror("Socket receive failed");
        exit(EXIT_FAILURE);
    }

    // Printing the message received from the client
    printf("Message received from client: %s\n", buffer);

    // Closing the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}