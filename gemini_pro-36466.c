//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Error handling macro
#define DIE(msg) do { perror(msg); exit(EXIT_FAILURE); } while(0)

int main(int argc, char **argv)
{
    // Socket descriptors
    int sockfd, newsockfd;

    // Server address
    struct sockaddr_in serv_addr;

    // Client address
    struct sockaddr_in cli_addr;

    // Buffer for incoming data
    char buffer[256];

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) DIE("socket");

    // Set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5555);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) DIE("bind");

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) DIE("listen");

    while (1)
    {
        // Accept incoming connection
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) sizeof(cli_addr));
        if (newsockfd < 0) DIE("accept");

        // Read data from client
        memset(buffer, 0, sizeof(buffer));
        if (read(newsockfd, buffer, sizeof(buffer)) < 0) DIE("read");

        // Print data from client
        printf("Client: %s\n", buffer);

        // Write data to client
        memset(buffer, 0, sizeof(buffer));
        strcpy(buffer, "Hello from server!");
        if (write(newsockfd, buffer, sizeof(buffer)) < 0) DIE("write");

        // Close client connection
        close(newsockfd);
    }

    // Close server socket
    close(sockfd);

    return 0;
}