//Gemma-7B DATASET v1.0 Category: Networking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, port, clientlen;
    struct sockaddr_in server_addr, client_addr;

    // Paranoia starts here
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd == -1)
    {
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        exit(1);
    }

    // Listen for clients
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd == -1)
    {
        exit(1);
    }

    // Read data from the client
    char buffer[MAX_BUFFER_SIZE];
    int num_bytes = read(newsockfd, buffer, MAX_BUFFER_SIZE);
    if (num_bytes == -1)
    {
        exit(1);
    }

    // Check if the data is valid
    if (strcmp(buffer, "HELLO") != 0)
    {
        exit(1);
    }

    // Send a response to the client
    write(newsockfd, "WELCOME!", 9);
    close(newsockfd);

    return 0;
}