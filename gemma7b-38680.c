//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, port, scan_port, num_ports = 100;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    port = 8080;
    struct sockaddr_in my_addr;
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(port);
    my_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Start scanning ports
    for (scan_port = 1; scan_port <= num_ports; scan_port++)
    {
        // Connect to a port
        struct sockaddr_in their_addr;
        their_addr.sin_family = AF_INET;
        their_addr.sin_port = htons(scan_port);
        their_addr.sin_addr.s_addr = INADDR_ANY;
        newsockfd = connect(sockfd, (struct sockaddr *)&their_addr, sizeof(their_addr));

        // Send and receive data
        send(newsockfd, "HELLO", 5, 0);
        recv(newsockfd, buf, 1024, 0);

        // Close the connection
        close(newsockfd);

        // Print the port number and the data received
        printf("Port %d: Data received: %s\n", scan_port, buf);
    }

    // Close the socket
    close(sockfd);

    return 0;
}