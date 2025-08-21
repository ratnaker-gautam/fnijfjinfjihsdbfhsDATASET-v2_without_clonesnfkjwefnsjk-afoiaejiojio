//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: medieval
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>

#define ERROR -1

int main()
{
    int sockfd, port, n, i;
    struct sockaddr_in srv_addr;

    // Set up the socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd == ERROR)
    {
        perror("Socket error");
        return ERROR;
    }

    // Get the server's address and port
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(port);
    srv_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) == ERROR)
    {
        perror("Connection error");
        return ERROR;
    }

    // Send a ping message
    n = write(sockfd, "Ping!", 5);
    if (n == ERROR)
    {
        perror("Write error");
        return ERROR;
    }

    // Receive the server's response
    n = read(sockfd, &i, sizeof(int));
    if (n == ERROR)
    {
        perror("Read error");
        return ERROR;
    }

    // Print the server's response
    printf("Server's response: %d\n", i);

    // Close the socket
    close(sockfd);

    return 0;
}