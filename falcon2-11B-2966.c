//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char send_msg[1000] = "Subject: Test mail\r\nFrom: sender@example.com\r\nTo: receiver@example.com\r\n\r\nHello, World!\r\n";
    char recv_msg[1000];
    socklen_t clilen;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Connect to the SMTP server
    if ((portno = 25) < 0) {
        perror("ERROR getting port number");
        exit(EXIT_FAILURE);
    }
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("ERROR, cannot resolve address");
        exit(EXIT_FAILURE);
    }
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    // Send email
    send(sockfd, send_msg, strlen(send_msg), 0);

    // Receive response
    bzero(recv_msg, 1000);
    clilen = sizeof(serv_addr);
    n = recv(sockfd, recv_msg, 1000, 0);
    if (n < 0) {
        perror("ERROR receiving response");
        exit(EXIT_FAILURE);
    }

    // Print response
    printf("Received response: %s\n", recv_msg);

    // Clean up
    close(sockfd);
    return 0;
}