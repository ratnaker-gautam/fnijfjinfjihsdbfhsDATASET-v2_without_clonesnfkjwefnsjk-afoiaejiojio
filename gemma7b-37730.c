//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_IP "192.168.1.10"
#define SERVER_PORT 8080

int main()
{
    int sockfd, n, err;
    struct sockaddr_in serv_addr;
    char ping_msg[] = "PING!";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(6));
    if (sockfd < 0)
    {
        perror("Socket creation error");
        exit(1);
    }

    // Define the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_aton(SERVER_IP, &serv_addr.sin_addr);

    // Send the ping message
    n = sendto(sockfd, ping_msg, sizeof(ping_msg), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (n < 0)
    {
        perror("Sending error");
        exit(1);
    }

    // Receive the reply message
    char reply_msg[256];
    n = recvfrom(sockfd, reply_msg, 256, 0, (struct sockaddr *)&serv_addr, NULL);
    if (n < 0)
    {
        perror("Receiving error");
        exit(1);
    }

    // Print the reply message
    printf("Reply: %s\n", reply_msg);

    // Close the socket
    close(sockfd);

    return 0;
}