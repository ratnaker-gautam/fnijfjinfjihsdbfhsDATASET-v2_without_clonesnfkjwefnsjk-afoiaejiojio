//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: high level of detail
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int sockfd, sin_port, i, j, recv_len, send_len;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    // Define the server port number
    sin_port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(sin_port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(sin_port);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Receive a message from a client
        recv_len = recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr *)&client_addr, NULL);

        // Print the client's address and the message
        printf("Client: %s:%d\n", inet_ntoa(client_addr.sin_addr), client_addr.sin_port);
        printf("Message: %s\n", buffer);

        // Send a response to the client
        send_len = sendto(sockfd, buffer, recv_len, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));

        // Check if the client has disconnected
        if (send_len < 0)
        {
            perror("Error sending response");
            exit(1);
        }
    }

    return 0;
}