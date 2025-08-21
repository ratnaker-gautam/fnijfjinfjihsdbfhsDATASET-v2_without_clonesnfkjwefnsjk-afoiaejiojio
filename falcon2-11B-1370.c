//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(12345);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket successfully created\n");

    // Send data to server
    strcpy(buffer, "Hello server!");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive data from server
    bzero(buffer, 1024);
    n = recv(sockfd, buffer, 1024, 0);
    if (n < 0)
    {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received data from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}