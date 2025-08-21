//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <string.h>

#define SERVER_PORT 8080
#define SERVER_NAME "localhost"

int main()
{
    int sockfd, port, n, err, i;
    struct sockaddr_in server_addr;
    char buf[1024];
    char msg[256] = "Ping!";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send the ping message
    n = write(sockfd, msg, sizeof(msg));
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive the reply message
    n = read(sockfd, buf, 1024);
    if (n < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the reply message
    printf("Reply: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}