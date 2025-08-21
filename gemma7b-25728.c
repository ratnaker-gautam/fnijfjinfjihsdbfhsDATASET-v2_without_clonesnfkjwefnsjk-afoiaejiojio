//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, port, n, len, buflen = 1024, flag = 0;
    char buf[buflen];
    struct sockaddr_in srv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    srv_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    n = accept(sockfd, NULL, NULL);
    if (n < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send and receive data
    while (flag == 0)
    {
        // Receive data
        len = recv(n, buf, buflen, 0);
        if (len > 0)
        {
            // Print data
            printf("Received: %s\n", buf);

            // Send data
            send(n, buf, len, 0);
        }

        // Check if the client has sent an end signal
        if (strcmp(buf, "end") == 0)
        {
            flag = 1;
        }
    }

    // Close the connection
    close(n);

    // Close the socket
    close(sockfd);

    return 0;
}