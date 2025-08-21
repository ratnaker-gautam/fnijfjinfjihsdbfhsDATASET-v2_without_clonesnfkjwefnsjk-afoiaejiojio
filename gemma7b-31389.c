//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 10
#define SERVER_PORT 8080

int main()
{
    int i, sockfd, ping_count = 0, server_addr_len;
    struct sockaddr_in server_addr;
    char ping_message[] = "Ping!";
    char recv_message[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send and receive ping messages
    for (i = 0; i < MAX_PINGS; i++)
    {
        send(sockfd, ping_message, sizeof(ping_message), 0);
        recv(sockfd, recv_message, sizeof(recv_message), 0);
        printf("Received: %s\n", recv_message);
        ping_count++;
    }

    // Close the socket
    close(sockfd);

    // Print the number of pings
    printf("Total pings: %d\n", ping_count);

    return 0;
}