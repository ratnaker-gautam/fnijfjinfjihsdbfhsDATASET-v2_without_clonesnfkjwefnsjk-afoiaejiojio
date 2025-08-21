//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, n;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[256];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        return 1;
    }

    // Set up the address struct
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8888); // Port number
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1"); // IP address

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return 1;
    }

    // Accept a connection
    cliaddr.sin_family = AF_INET;
    cliaddr.sin_port = 0; // Zero means accept any
    if ((n = sizeof(cliaddr))!= sizeof(struct sockaddr_in)) {
        perror("address size");
        return 1;
    }

    if ((sockfd = accept(sockfd, (struct sockaddr *)&cliaddr, (socklen_t*)&n)) < 0) {
        perror("accept");
        return 1;
    }

    // Receive data from the client
    while ((n = recv(sockfd, buffer, 256, 0)) > 0) {
        printf("Received: %s\n", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}