//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, port;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    port = ntohs(client_addr.sin_port);
    printf("Client connected from port %d\n", port);

    while (1)
    {
        // Receive data from client
        int recv_bytes = recv(newsockfd, buffer, 1024, 0);
        if (recv_bytes < 0)
        {
            perror("Error receiving data");
            break;
        }

        // Print data received from client
        printf("Received: %s\n", buffer);

        // Send data back to client
        int send_bytes = send(newsockfd, buffer, recv_bytes, 0);
        if (send_bytes < 0)
        {
            perror("Error sending data");
            break;
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}