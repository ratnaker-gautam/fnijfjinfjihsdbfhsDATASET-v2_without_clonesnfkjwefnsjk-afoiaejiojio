//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: systematic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
    int sockfd, i, j, result;
    struct sockaddr_in servaddr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Define the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send a ping message
    buf[0] = 'P';
    buf[1] = 'I';
    buf[2] = 'N';
    buf[3] = 'G';
    buf[4] = '\0';
    result = sendto(sockfd, buf, 5, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (result < 0)
    {
        perror("Error sending ping message");
        return 1;
    }

    // Receive the ping reply
    result = recvfrom(sockfd, buf, 1024, 0, (struct sockaddr *)&servaddr, NULL);
    if (result < 0)
    {
        perror("Error receiving ping reply");
        return 1;
    }

    // Print the ping reply
    printf("Ping reply: %s\n", buf);

    // Close the socket
    close(sockfd);

    return 0;
}