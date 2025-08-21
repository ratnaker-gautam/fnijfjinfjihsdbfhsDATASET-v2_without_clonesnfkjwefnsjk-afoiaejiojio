//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int sockfd, connfd, len;
    struct sockaddr_in servaddr, cliaddr;

    // create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // initialize the server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);

    // bind the socket to the server address
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for connections
    if (listen(sockfd, 5) == -1)
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port 8080...\n");

    // accept a connection
    len = sizeof(cliaddr);
    connfd = accept(sockfd, (struct sockaddr*)&cliaddr, &len);
    if (connfd == -1)
    {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    // receive and send data
    char buffer[1024];
    while (1)
    {
        // receive data from the client
        int n = recv(connfd, buffer, sizeof(buffer), 0);
        if (n == 0)
        {
            // client disconnected
            printf("Client disconnected\n");
            break;
        }
        else if (n == -1)
        {
            perror("recv failed");
            break;
        }

        // process the data
        printf("Received: %s\n", buffer);

        // send data back to the client
        n = send(connfd, buffer, n, 0);
        if (n == -1)
        {
            perror("send failed");
            break;
        }
    }

    // close the connection and the socket
    close(connfd);
    close(sockfd);

    return 0;
}