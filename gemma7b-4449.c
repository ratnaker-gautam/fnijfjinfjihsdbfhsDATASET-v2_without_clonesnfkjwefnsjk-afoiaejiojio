//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int sockfd, newsockfd, port, n, i;
    char buffer[1024], hostname[256], ip[16];
    struct sockaddr_in server_addr, client_addr;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    server_addr.sin_port = htons(8888);
    server_addr.sin_family = AF_INET;
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for clients
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);

    // Get the client's hostname and IP address
    gethostname(client_addr.sin_addr.s_addr, hostname);
    inet_ntop(client_addr.sin_addr.s_addr, ip, sizeof(ip));

    // Send a welcome message to the client
    write(newsockfd, "Welcome to the Port Scanner!", 26);

    // Receive the client's port number
    read(newsockfd, &port, sizeof(port));

    // Scan for ports
    for (i = 1; i <= port; i++)
    {
        // Create a port number string
        char port_str[6];
        sprintf(port_str, "%d", i);

        // Check if the port is open
        int status = connect(sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr));

        // If the port is open, print its status
        if (status == 0)
        {
            printf("Port %s is open.\n", port_str);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}