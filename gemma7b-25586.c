//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_NAME "localhost"
#define SERVER_PORT 5000

int main()
{
    int sockfd, n, err;
    struct sockaddr_in server_addr;
    char ping_message[] = "Ping!";
    char receive_message[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(5));
    if (sockfd < 0)
    {
        perror("Socket creation error");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_NAME, &server_addr.sin_addr);

    // Send the ping message
    n = sendto(sockfd, ping_message, sizeof(ping_message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (n < 0)
    {
        perror("Sending error");
        exit(1);
    }

    // Receive the reply message
    n = recvfrom(sockfd, receive_message, sizeof(receive_message), 0, (struct sockaddr *)&server_addr, NULL);
    if (n < 0)
    {
        perror("Receiving error");
        exit(1);
    }

    // Print the reply message
    printf("Reply: %s\n", receive_message);

    // Close the socket
    close(sockfd);

    return 0;
}