//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: medieval
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define HOST_NAME "localhost"
#define PORT_NUMBER 8080

int main()
{
    int sockfd, err, i, n;
    struct sockaddr_in sock_addr;
    char message[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(PORT_NUMBER));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Set up the socket address
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(PORT_NUMBER);
    inet_aton(HOST_NAME, &sock_addr.sin_addr);

    // Send a message
    strcpy(message, "Hello, from the knight of the round table!");
    n = sendto(sockfd, message, strlen(message), 0, (struct sockaddr *)&sock_addr, sizeof(sock_addr));
    if (n < 0)
    {
        perror("Error sending message");
        return 1;
    }

    // Receive a message
    n = recvfrom(sockfd, message, 1024, 0, (struct sockaddr *)&sock_addr, NULL);
    if (n < 0)
    {
        perror("Error receiving message");
        return 1;
    }

    // Print the message
    printf("Message received: %s\n", message);

    // Close the socket
    close(sockfd);

    return 0;
}