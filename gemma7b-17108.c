//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, port;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Listen on port 8080
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error listening on port");
        return 1;
    }

    // Accept connection from client
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        return 1;
    }

    // Send and receive data
    while (1)
    {
        // Receive data from client
        int bytes_read = recv(newsockfd, buffer, 1024, 0);
        if (bytes_read < 0)
        {
            perror("Error receiving data");
            break;
        }

        // Print data received from client
        printf("Received: %s", buffer);

        // Send data to client
        int bytes_sent = send(newsockfd, buffer, bytes_read, 0);
        if (bytes_sent < 0)
        {
            perror("Error sending data");
            break;
        }

        // Check if client has closed connection
        if (bytes_read == 0)
        {
            break;
        }
    }

    // Close connection
    close(newsockfd);
    close(sockfd);

    return 0;
}