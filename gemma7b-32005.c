//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: post-apocalyptic
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_NAME "192.168.1.1"

int main()
{
    int sockfd, result, send_len, recv_len;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Connect to the server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);

    result = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (result < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    // Send a ping message
    send_len = send(sockfd, "PING", 5, 0);
    if (send_len < 0)
    {
        perror("Error sending message");
        return 1;
    }

    // Receive the ping response
    recv_len = recv(sockfd, buffer, 1024, 0);
    if (recv_len < 0)
    {
        perror("Error receiving message");
        return 1;
    }

    // Print the ping response
    printf("Received: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}