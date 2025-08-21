//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: medieval
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>

#define HOST_NAME "localhost"
#define PORT_NUMBER 50001

int main()
{
    int sockfd, result;
    struct sockaddr_in sock_addr;
    char msg[1024] = "O brave knight, doth thy blade ping to the distant server";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(5));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Set up the socket address
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_port = htons(PORT_NUMBER);
    sock_addr.sin_addr.s_addr = inet_addr(HOST_NAME);

    // Send a message to the server
    result = send(sockfd, msg, sizeof(msg), 0);
    if (result < 0)
    {
        perror("Error sending message");
        return 1;
    }

    // Receive a message from the server
    char recv_msg[1024];
    result = recv(sockfd, recv_msg, sizeof(recv_msg), 0);
    if (result < 0)
    {
        perror("Error receiving message");
        return 1;
    }

    // Print the received message
    printf("The server's response: %s\n", recv_msg);

    // Close the socket
    close(sockfd);

    return 0;
}