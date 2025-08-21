//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, len, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0); // Create socket
    if (sockfd < 0)
    {
        printf("Failed to create socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr)); // Initialize server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) // Bind to port
    {
        printf("Failed to bind");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) // Listen for incoming connections
    {
        printf("Failed to listen");
        exit(1);
    }

    while (1)
    {
        printf("Waiting for connection...\n");
        len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&len); // Accept incoming connection

        if (newsockfd < 0)
        {
            printf("Failed to accept");
            exit(1);
        }

        printf("Connection accepted\n");

        while (1)
        {
            memset(buffer, 0, MAX);
            read(newsockfd, buffer, MAX); // Read data from client

            for (i = 0; i < strlen(buffer); i++)
            {
                if (buffer[i] == '\n') // Check for end of line character
                {
                    break;
                }
            }

            buffer[i] = '\0'; // Add null character to end of string

            printf("Received message: %s\n", buffer);

            int sum = 0;
            int j = 0;
            while (buffer[j])
            {
                sum += buffer[j];
                j++;
            }

            char checksum[MAX];
            sprintf(checksum, "%d", sum); // Calculate checksum

            write(newsockfd, checksum, MAX); // Send checksum to client

            if (strcmp(buffer, "exit") == 0) // Check if client wants to exit
            {
                printf("Client disconnected\n");
                break;
            }
        }

        close(newsockfd); // Close connection
    }

    return 0;
}