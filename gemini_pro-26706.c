//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    /* Create a socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    /* Set server address */
    portno = 25; // Standard SMTP port
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost

    /* Connect to server */
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    /* Receive welcome message */
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving welcome message");
        exit(1);
    }
    printf("%s", buffer);

    /* Send HELO command */
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "HELO %s\r\n", "client");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending HELO command");
        exit(1);
    }

    /* Receive HELO response */
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving HELO response");
        exit(1);
    }
    printf("%s", buffer);

    /* Send MAIL FROM command */
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "MAIL FROM: <%s>\r\n", "sender@example.com");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending MAIL FROM command");
        exit(1);
    }

    /* Receive MAIL FROM response */
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving MAIL FROM response");
        exit(1);
    }
    printf("%s", buffer);

    /* Send RCPT TO command */
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "RCPT TO: <%s>\r\n", "recipient@example.com");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending RCPT TO command");
        exit(1);
    }

    /* Receive RCPT TO response */
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving RCPT TO response");
        exit(1);
    }
    printf("%s", buffer);

    /* Send DATA command */
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "DATA\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending DATA command");
        exit(1);
    }

    /* Receive DATA response */
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving DATA response");
        exit(1);
    }
    printf("%s", buffer);

    /* Send email message */
    memset(buffer, 0, sizeof(buffer));
    sprintf(buffer, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Error sending email message");
        exit(1);
    }

    /* Receive QUIT response */
    memset(buffer, 0, sizeof(buffer));
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("Error receiving QUIT response");
        exit(1);
    }
    printf("%s", buffer);

    /* Close the connection */
    close(sockfd);

    return 0;
}