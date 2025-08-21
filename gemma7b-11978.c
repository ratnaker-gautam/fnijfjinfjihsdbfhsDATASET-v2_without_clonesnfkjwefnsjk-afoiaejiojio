//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clilen, n, i, j, flag = 0;
    char buffer[1024], filename[256], data[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 10);

    // Accept a client connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive file name from client
    n = read(newsockfd, filename, 256);
    if (n < 0)
    {
        perror("Error receiving file name");
        exit(1);
    }

    // Send confirmation to client
    write(newsockfd, "File name received", 20);

    // Receive file data from client
    n = read(newsockfd, data, 1024);
    if (n < 0)
    {
        perror("Error receiving file data");
        exit(1);
    }

    // Store file data in a temporary file
    FILE *fp = fopen("temp.txt", "w");
    fwrite(data, n, 1, fp);
    fclose(fp);

    // Send file data to client
    write(newsockfd, "File data sent", 20);

    // Close client connection
    close(newsockfd);

    // Close socket
    close(sockfd);

    return 0;
}