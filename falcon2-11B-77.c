//Falcon2-11B DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket failed");
        return 1;
    }

    // Assign port number
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0)
    {
        perror("listen failed");
        return 1;
    }

    printf("Server started on port %d\n", portno);

    while (1)
    {
        // Accept a connection
        if ((n = accept(sockfd, (struct sockaddr*)NULL, NULL)) < 0)
        {
            perror("accept failed");
            return 1;
        }

        printf("Connection accepted from %s\n", inet_ntoa(serv_addr.sin_addr));

        // Receive data from the client
        bzero(buffer, 1024);
        n = recv(n, buffer, 1024, 0);

        // Process the received data
        printf("Received from client: %s\n", buffer);

        // Send a response back to the client
        sprintf(buffer, "Hello, %s\n", buffer);
        send(n, buffer, strlen(buffer), 0);

        close(n);
    }

    return 0;
}