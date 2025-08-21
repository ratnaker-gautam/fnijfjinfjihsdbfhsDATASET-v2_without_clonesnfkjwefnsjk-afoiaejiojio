//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: creative
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define BUFF_SIZE 128

int main()
{
    int sockfd, i, n, bytes_sent, bytes_received, ping_status = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFF_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(5));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return -1;
    }

    // Define the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(65432);
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Send a ping message
    sprintf(buffer, "Ping!");
    bytes_sent = sendto(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (bytes_sent < 0)
    {
        perror("Error sending message");
        return -1;
    }

    // Receive the pong message
    bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&serv_addr, NULL);
    if (bytes_received < 0)
    {
        perror("Error receiving message");
        return -1;
    }

    // Check if the pong message is correct
    if (strcmp(buffer, "Pong!") == 0)
    {
        ping_status = 1;
    }

    // Print the ping status
    if (ping_status)
    {
        printf("Ping successful!\n");
    }
    else
    {
        printf("Ping failed.\n");
    }

    // Close the socket
    close(sockfd);

    return 0;
}