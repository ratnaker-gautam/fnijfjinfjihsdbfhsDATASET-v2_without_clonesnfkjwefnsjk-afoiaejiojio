//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define SERVER_NAME "localhost"
#define SERVER_PORT 8080

int main()
{
    int sockfd, n, err, status;
    struct sockaddr_in serv_addr;
    char buf[1024], msg[256];

    // Connect to the server
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a message to the server
    sprintf(msg, "Are you alive?");
    n = send(sockfd, msg, sizeof(msg), 0);
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message from the server
    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Check if the server is alive
    if (strcmp(buf, "Alive") == 0)
    {
        printf("Server is alive!\n");
    }
    else
    {
        printf("Server is not alive!\n");
    }

    // Close the socket
    close(sockfd);

    return 0;
}