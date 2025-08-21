//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char recvbuf[1024];
    char sendbuf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Connect to the POP3 server
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Receive the greeting message from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Send the USER command
    sprintf(sendbuf, "USER username\r\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Receive the response from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Send the PASS command
    sprintf(sendbuf, "PASS password\r\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Receive the response from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Send the STAT command
    sprintf(sendbuf, "STAT\r\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Receive the response from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Send the LIST command
    sprintf(sendbuf, "LIST\r\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Receive the response from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Send the RETR command
    sprintf(sendbuf, "RETR 1\r\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Receive the response from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Send the DELE command
    sprintf(sendbuf, "DELE 1\r\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Receive the response from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Send the QUIT command
    sprintf(sendbuf, "QUIT\r\n");
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    // Receive the response from the server
    recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    printf("%s", recvbuf);

    // Close the socket
    close(sockfd);

    return 0;
}