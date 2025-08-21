//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: configurable
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        return -1;
    }

    // Set up address structure
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8080);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf("Error connecting to server\n");
        return -1;
    }

    // Send data to the server
    char message[] = "Hello, server!";
    send(sockfd, message, sizeof(message), 0);

    // Receive data from the server
    char buffer[256];
    int n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n < 0)
    {
        printf("Error receiving data\n");
        return -1;
    }

    // Print the received data
    printf("Received data: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}