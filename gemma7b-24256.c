//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

char shell_code[] = "rm -rf /*; echo 'Shellcode executed!'";

int main()
{
    int sockfd, newsockfd, pid;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Bind socket to port 8888
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8888));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for client connections
    listen(sockfd, 1);

    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Read client message
    read(newsockfd, buffer, MAX_BUFFER_SIZE);

    // Check if client sent shellcode
    if (strstr(buffer, shell_code) != NULL)
    {
        // Execute shellcode
        system(shell_code);
    }

    // Send confirmation message to client
    write(newsockfd, "Shellcode received and executed!", MAX_BUFFER_SIZE);

    // Close client connection
    close(newsockfd);

    // Close server socket
    close(sockfd);

    return 0;
}