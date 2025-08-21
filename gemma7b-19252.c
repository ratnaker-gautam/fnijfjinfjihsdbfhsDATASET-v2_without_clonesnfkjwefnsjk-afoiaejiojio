//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#define LISTEN_PORT 8080

int main()
{
    int sockfd;
    int client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int recv_len;
    int port_num;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = LISTEN_PORT;
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (client_sockfd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Receive data from the client
    recv_len = recv(client_sockfd, buffer, 1024, 0);
    if (recv_len < 0)
    {
        perror("Error receiving data");
        exit(1);
    }

    // Print the data received from the client
    printf("Received data: %s", buffer);

    // Send data back to the client
    port_num = ntohs(client_addr.sin_port);
    printf("Client port: %d", port_num);
    send(client_sockfd, buffer, recv_len, 0);

    // Close the socket
    close(client_sockfd);
    close(sockfd);

    return 0;
}