//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: Romeo and Juliet
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT_START 1200
#define PORT_END 2000

int main()
{
    int sockfd, port, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_START);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    printf("Server listening on port %d...\n", PORT_START);

    for (;;)
    {
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (client_sockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Send a message to the client
        write(client_sockfd, "Hello, world!", 13);

        // Receive a message from the client
        read(client_sockfd, buffer, 1024);

        // Print the client's message
        printf("Client: %s\n", buffer);

        // Close the client socket
        close(client_sockfd);
    }

    close(sockfd);

    return 0;
}