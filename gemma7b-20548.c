//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];
    int port = 8080;
    int numbytes;
    int i = 0;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    inet_pton(AF_INET, "192.168.1.10", &servaddr.sin_addr);

    // Send a ping message
    sprintf(buf, "Ping!");
    numbytes = sendto(sockfd, buf, strlen(buf) + 1, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (numbytes < 0)
    {
        perror("Error sending ping message");
        exit(1);
    }

    // Receive the ping response
    numbytes = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&servaddr, NULL);
    if (numbytes < 0)
    {
        perror("Error receiving ping response");
        exit(1);
    }

    // Print the ping response
    printf("Received ping response: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}