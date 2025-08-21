//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, port, i, n, recv_len, send_len;
    char buf[1024];

    // Bind to a port
    port = 8080;
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connections
    while (1)
    {
        // Get the client's address and port
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        // Accept the client's connection
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

        // Send a welcome message to the client
        send_len = send(client_sockfd, "Welcome to the server!", 20, 0);
        if (send_len < 0)
        {
            perror("Error sending message");
            close(client_sockfd);
            continue;
        }

        // Receive data from the client
        recv_len = recv(client_sockfd, buf, 1024, 0);
        if (recv_len < 0)
        {
            perror("Error receiving data");
            close(client_sockfd);
            continue;
        }

        // Print the client's message
        printf("Client: %s:%d > %s\n", client_addr.sin_addr.s_addr, client_addr.sin_port, buf);

        // Send a response to the client
        send_len = send(client_sockfd, "Server: Hello, client!", 20, 0);
        if (send_len < 0)
        {
            perror("Error sending message");
            close(client_sockfd);
            continue;
        }

        // Close the client's connection
        close(client_sockfd);
    }

    return 0;
}