//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 9000
#define MAX_BUF 1024

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[MAX_BUF];
    char sendline[MAX_BUF];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send a message to the server
    printf("Enter your message: ");
    fgets(sendline, MAX_BUF, stdin);
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive a response from the server
    if (recv(sockfd, buf, MAX_BUF, 0) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the response
    printf("Response from the server: %s", buf);

    // Close the socket
    close(sockfd);

    return 0;
}