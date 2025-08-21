//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(25);
    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the greeting
    char greeting[] = "HELO world";
    if (send(sockfd, greeting, strlen(greeting), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the greeting response
    char response[1024];
    int n;
    if ((n = recv(sockfd, response, sizeof(response), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Greeting response: %s", response);

    // Send the MAIL FROM command
    char mailfrom[] = "MAIL FROM: <me@example.com>";
    if (send(sockfd, mailfrom, strlen(mailfrom), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the MAIL FROM response
    if ((n = recv(sockfd, response, sizeof(response), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("MAIL FROM response: %s", response);

    // Send the RCPT TO command
    char rcptto[] = "RCPT TO: <you@example.com>";
    if (send(sockfd, rcptto, strlen(rcptto), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the RCPT TO response
    if ((n = recv(sockfd, response, sizeof(response), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("RCPT TO response: %s", response);

    // Send the DATA command
    char data[] = "DATA";
    if (send(sockfd, data, strlen(data), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the DATA response
    if ((n = recv(sockfd, response, sizeof(response), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("DATA response: %s", response);

    // Send the email message
    char message[] = "Subject: Hello world\n\nThis is an email message.";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Send the end of message marker
    char eom[] = ".";
    if (send(sockfd, eom, strlen(eom), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the QUIT response
    if ((n = recv(sockfd, response, sizeof(response), 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("QUIT response: %s", response);

    // Close the socket
    close(sockfd);

    return 0;
}