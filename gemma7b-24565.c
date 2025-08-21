//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: brave
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define SERVER_PORT 8080
#define SERVER_NAME "192.168.1.10"

int main()
{

    // Declare variables
    int sockfd, port, n, err, i, recv_len;
    struct sockaddr_in serv_addr;
    char recv_buf[4096];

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

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    // Send a ping message
    char msg[] = "PING!";
    send(sockfd, msg, strlen(msg), 0);

    // Receive the server's response
    recv_len = recv(sockfd, recv_buf, 4096, 0);

    // Print the server's response
    printf("Received: %s\n", recv_buf);

    // Close the socket
    close(sockfd);

    return 0;
}