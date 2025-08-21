//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 25

typedef struct {
    char *from;
    char *to;
    char *subject;
    char *body;
} Email;

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_IP, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the HELO command
    char helo[] = "HELO localhost\r\n";
    if (send(sockfd, helo, strlen(helo), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    char recvbuf[1024];
    int numbytes;
    numbytes = recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    if (numbytes < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvbuf);

    // Send the MAIL FROM command
    char mailfrom[1024];
    sprintf(mailfrom, "MAIL FROM: <%s>\r\n", "sender@example.com");
    if (send(sockfd, mailfrom, strlen(mailfrom), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    numbytes = recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    if (numbytes < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvbuf);

    // Send the RCPT TO command
    char rcptto[1024];
    sprintf(rcptto, "RCPT TO: <%s>\r\n", "recipient@example.com");
    if (send(sockfd, rcptto, strlen(rcptto), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    numbytes = recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    if (numbytes < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvbuf);

    // Send the DATA command
    char data[] = "DATA\r\n";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    numbytes = recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    if (numbytes < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvbuf);

    // Send the email body
    char body[] = "This is the body of the email.\r\n";
    if (send(sockfd, body, strlen(body), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Send the dot (.) command to terminate the email
    char dot[] = ".\r\n";
    if (send(sockfd, dot, strlen(dot), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    numbytes = recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    if (numbytes < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvbuf);

    // Send the QUIT command
    char quit[] = "QUIT\r\n";
    if (send(sockfd, quit, strlen(quit), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the server response
    numbytes = recv(sockfd, recvbuf, sizeof(recvbuf), 0);
    if (numbytes < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("%s", recvbuf);

    // Close the socket
    close(sockfd);

    return 0;
}