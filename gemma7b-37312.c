//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Socket error");
        exit(1);
    }

    // Bind to port
    server_addr.sin_port = htons(8080);
    server_addr.sin_family = AF_INET;
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind error");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 10);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Accept error");
        exit(1);
    }

    // Send and receive data
    char buffer[MAX_BUFFER_SIZE];
    int bytes_read, bytes_written;

    // Receive data
    bytes_read = read(newsockfd, buffer, MAX_BUFFER_SIZE);
    if (bytes_read < 0)
    {
        perror("Read error");
        exit(1);
    }

    // Print data
    printf("Received: %s", buffer);

    // Send data
    bytes_written = write(newsockfd, buffer, bytes_read);
    if (bytes_written < 0)
    {
        perror("Write error");
        exit(1);
    }

    // Close connection
    close(newsockfd);

    return 0;
}