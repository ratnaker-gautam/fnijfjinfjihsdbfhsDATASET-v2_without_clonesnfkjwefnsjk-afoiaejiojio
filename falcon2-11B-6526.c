//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main()
{
    // Create a socket
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Set up server address struct
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0)
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port 8080...\n");

    for(;;)
    {
        // Accept a connection
        clilen = sizeof(cli_addr);
        if ((portno = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen)) < 0)
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Get data from client
        char buf[256];
        if (read(portno, buf, 255) < 0)
        {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        printf("From client: %s\n", buf);

        // Send data to client
        if (write(portno, "Hello client", 11) < 0)
        {
            perror("write failed");
            exit(EXIT_FAILURE);
        }

        printf("Sent: %s\n", "Hello client");

        // Close socket
        close(portno);
    }

    return 0;
}