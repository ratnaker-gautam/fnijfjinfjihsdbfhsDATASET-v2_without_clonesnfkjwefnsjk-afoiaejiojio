//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_IP "192.168.1.1"
#define SERVER_PORT 8080

int main()
{
    int sockfd, err, send_len, recv_len;
    char buffer[1024];
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Connect to the server
    err = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (err < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a ping message
    send_len = write(sockfd, "PING", 5);
    if (send_len < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a reply message
    recv_len = read(sockfd, buffer, 1024);
    if (recv_len < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the reply message
    printf("Reply: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}