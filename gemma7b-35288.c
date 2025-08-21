//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: protected
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int sockfd, port, n, err, flags = 0;
    struct sockaddr_in servaddr;
    char buf[1024];

    // Setting up the server
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Creating the socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(IPPROTO_TCP));

    // Connecting to the server
    err = connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (err)
    {
        perror("Error connecting to the server");
        exit(1);
    }

    // Sending and receiving data
    n = write(sockfd, "PING", 5);
    if (n < 0)
    {
        perror("Error sending data");
        exit(1);
    }

    n = read(sockfd, buf, 1024);
    if (n < 0)
    {
        perror("Error receiving data");
        exit(1);
    }

    // Closing the socket
    close(sockfd);

    // Printing the server's response
    printf("Server's response: %s\n", buf);

    return 0;
}