//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: puzzling
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

#define HOST_NAME "localhost"
#define PORT_NUMBER 8080

int main()
{
    int sockfd, err, ping_status = 0;
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT_NUMBER));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_NUMBER);
    server_addr.sin_addr.s_addr = inet_addr(HOST_NAME);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a ping message
    write(sockfd, "PING", 5);

    // Receive the ping response
    char response[1024];
    err = read(sockfd, response, 1024);

    // Check if the ping was successful
    if (err > 0 && strstr(response, "PING") != NULL)
    {
        ping_status = 1;
    }

    // Close the socket
    close(sockfd);

    // Print the ping status
    if (ping_status)
    {
        printf("Ping successful!\n");
    }
    else
    {
        printf("Ping failed.\n");
    }

    return 0;
}