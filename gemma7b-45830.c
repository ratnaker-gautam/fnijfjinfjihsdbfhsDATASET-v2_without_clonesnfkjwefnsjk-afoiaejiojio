//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define HOST_NAME "127.0.0.1"
#define PORT 8080

int main()
{
    int sockfd, result;
    struct sockaddr_in servaddr;
    char msg[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST_NAME, &servaddr.sin_addr);

    // Send a ping message
    sprintf(msg, "Ping!");
    result = sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (result < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a reply message
    result = recvfrom(sockfd, msg, 1024, 0, (struct sockaddr *)&servaddr, NULL);
    if (result < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the reply message
    printf("Reply: %s\n", msg);

    // Close the socket
    close(sockfd);

    return 0;
}