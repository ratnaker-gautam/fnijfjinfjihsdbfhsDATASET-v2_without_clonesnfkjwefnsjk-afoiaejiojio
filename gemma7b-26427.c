//Gemma-7B DATASET v1.0 Category: Networking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

void handle_client(int sockfd)
{
    char buffer[1024];
    int recv_size;

    // Receive data from client
    recv_size = recv(sockfd, buffer, 1024, 0);

    // Print data received from client
    printf("Client: %s\n", buffer);

    // Send data back to client
    send(sockfd, buffer, recv_size, 0);

    close(sockfd);
}

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    int listen_fd, client_fd;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

    // Bind the socket to a port
    server_addr.sin_port = htons(PORT);
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for clients
    listen(sockfd, 10);

    // Accept a client connection
    client_fd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

    // Handle the client
    handle_client(client_fd);

    close(sockfd);

    return 0;
}