//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

void error(const char *msg)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[])
{
    int sockfd, new_fd;
    struct sockaddr_in address;
    struct sockaddr_in client_address;
    int addrlen = sizeof(client_address);
    char buffer[1024];
    char *hello = "Hello, client!";
    int n;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
        error("socket creation failed");

    // Set the address information
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
        error("binding failed");

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0)
        error("listening failed");

    printf("Server listening on port %d\n", PORT);

    while (1)
    {
        // Accept incoming connections
        new_fd = accept(sockfd, (struct sockaddr *)&client_address, &addrlen);
        if (new_fd == -1)
            error("accept failed");

        printf("New connection accepted\n");

        // Send a message to the client
        n = send(new_fd, hello, strlen(hello), 0);
        if (n == -1)
            error("send failed");

        printf("Message sent\n");

        // Close the connection
        close(new_fd);
    }

    return 0;
}