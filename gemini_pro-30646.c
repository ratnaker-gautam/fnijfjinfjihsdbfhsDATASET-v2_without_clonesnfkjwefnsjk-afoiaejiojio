//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Okay, so we're going to make an email client. Let's start!

    // First, we need to set up the socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Now we need to set up the server address.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Let's connect to the server.
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Okay, we're connected! Let's send a HELO message.
    char buffer[1024];
    strcpy(buffer, "HELO localhost\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Now let's receive the server's response.
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return 1;
    }

    // Let's print out the server's response.
    printf("%s", buffer);

    // Now let's send a MAIL FROM message.
    strcpy(buffer, "MAIL FROM: <sender@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Now let's receive the server's response.
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return 1;
    }

    // Let's print out the server's response.
    printf("%s", buffer);

    // Now let's send a RCPT TO message.
    strcpy(buffer, "RCPT TO: <recipient@example.com>\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Now let's receive the server's response.
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return 1;
    }

    // Let's print out the server's response.
    printf("%s", buffer);

    // Now let's send a DATA message.
    strcpy(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Now let's receive the server's response.
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return 1;
    }

    // Let's print out the server's response.
    printf("%s", buffer);

    // Now let's send the email body.
    strcpy(buffer, "Hello world!\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Now let's send a . message to indicate the end of the email body.
    strcpy(buffer, ".\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Now let's receive the server's response.
    if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        return 1;
    }

    // Let's print out the server's response.
    printf("%s", buffer);

    // Now let's send a QUIT message.
    strcpy(buffer, "QUIT\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
        perror("send");
        return 1;
    }

    // Now let's close the socket.
    close(sockfd);

    return 0;
}