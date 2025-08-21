//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: synchronous
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_NAME "localhost"

int main()
{
    int sockfd, send_len, recv_len;
    struct sockaddr_in serv_addr;
    char send_buf[1024] = "HELLO WORLD";
    char recv_buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a message
    send_len = send(sockfd, send_buf, sizeof(send_buf), 0);
    if (send_len < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Receive a message
    recv_len = recv(sockfd, recv_buf, sizeof(recv_buf), 0);
    if (recv_len < 0)
    {
        perror("Error receiving message");
        exit(1);
    }

    // Print the received message
    printf("Received message: %s\n", recv_buf);

    // Close the socket
    close(sockfd);

    return 0;
}