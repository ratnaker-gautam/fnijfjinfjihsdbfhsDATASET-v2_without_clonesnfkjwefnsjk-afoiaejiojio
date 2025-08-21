//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Set up the socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the HELO command
    char *helo_command = "HELO localhost\r\n";
    if (send(sockfd, helo_command, strlen(helo_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    char response[1024];
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("%s", response);

    // Send the MAIL FROM command
    char *mail_from_command = "MAIL FROM: <sender@example.com>\r\n";
    if (send(sockfd, mail_from_command, strlen(mail_from_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("%s", response);

    // Send the RCPT TO command
    char *rcpt_to_command = "RCPT TO: <recipient@example.com>\r\n";
    if (send(sockfd, rcpt_to_command, strlen(rcpt_to_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("%s", response);

    // Send the DATA command
    char *data_command = "DATA\r\n";
    if (send(sockfd, data_command, strlen(data_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("%s", response);

    // Send the email body
    char *email_body = "This is the body of the email.\r\n";
    if (send(sockfd, email_body, strlen(email_body), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Send the CRLF to end the email body
    char *crlf = "\r\n";
    if (send(sockfd, crlf, strlen(crlf), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Send the QUIT command
    char *quit_command = "QUIT\r\n";
    if (send(sockfd, quit_command, strlen(quit_command), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the response
    printf("%s", response);

    // Close the socket
    if (close(sockfd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return 0;
}