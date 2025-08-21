//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, portno = 8080;
    char buffer[MAX_BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int clilen = sizeof(cli_addr);

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive the subnet mask from the client
    recv(newsockfd, buffer, MAX_BUFFER_SIZE, NULL);
    printf("Received subnet mask: %s\n", buffer);

    // Calculate the subnet mask in binary
    int subnet_mask_length = calculate_subnet_mask_length(buffer);
    printf("Subnet mask length: %d\n", subnet_mask_length);

    // Send the subnet mask length to the client
    send(newsockfd, &subnet_mask_length, sizeof(int), NULL);

    // Close the connection
    close(newsockfd);

    return 0;
}

int calculate_subnet_mask_length(char *subnet_mask)
{
    int i = 0;
    int subnet_mask_length = 0;

    // Iterate over the subnet mask until a slash is found
    for (; subnet_mask[i] != '/'; i++)
    {
        subnet_mask_length++;
    }

    // Add one to the length for the slash
    subnet_mask_length++;

    return subnet_mask_length;
}