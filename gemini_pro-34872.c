//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_BUF_SIZE 1024

// Function to send email
int send_email(char *from, char *to, char *subject, char *body)
{
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        return -1;
    }

    // Get the IP address of the SMTP server
    struct hostent *host = gethostbyname("localhost");
    if (host == NULL)
    {
        perror("gethostbyname");
        return -1;
    }

    // Connect to the SMTP server
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(25);
    serv_addr.sin_addr = *((struct in_addr *)host->h_addr);
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("connect");
        return -1;
    }

    // Receive the SMTP server's greeting
    char buf[MAX_BUF_SIZE];
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) < 0)
    {
        perror("recv");
        return -1;
    }

    // Send the HELO command
    snprintf(buf, MAX_BUF_SIZE, "HELO localhost\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    // Receive the SMTP server's response
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) < 0)
    {
        perror("recv");
        return -1;
    }

    // Send the MAIL FROM command
    snprintf(buf, MAX_BUF_SIZE, "MAIL FROM: <%s>\r\n", from);
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    // Receive the SMTP server's response
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) < 0)
    {
        perror("recv");
        return -1;
    }

    // Send the RCPT TO command
    snprintf(buf, MAX_BUF_SIZE, "RCPT TO: <%s>\r\n", to);
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    // Receive the SMTP server's response
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) < 0)
    {
        perror("recv");
        return -1;
    }

    // Send the DATA command
    snprintf(buf, MAX_BUF_SIZE, "DATA\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    // Receive the SMTP server's response
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) < 0)
    {
        perror("recv");
        return -1;
    }

    // Send the email body
    snprintf(buf, MAX_BUF_SIZE, "From: %s\r\n", from);
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    snprintf(buf, MAX_BUF_SIZE, "To: %s\r\n", to);
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    snprintf(buf, MAX_BUF_SIZE, "Subject: %s\r\n", subject);
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    snprintf(buf, MAX_BUF_SIZE, "\r\n%s\r\n", body);
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    // Send the end of the email
    snprintf(buf, MAX_BUF_SIZE, ".\r\n");
    if (send(sockfd, buf, strlen(buf), 0) < 0)
    {
        perror("send");
        return -1;
    }

    // Receive the SMTP server's response
    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) < 0)
    {
        perror("recv");
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}

// Main function
int main()
{
    // Set the sender, recipient, subject, and body of the email
    char *from = "from@example.com";
    char *to = "to@example.com";
    char *subject = "This is a test email";
    char *body = "This is the body of the test email";

    // Send the email
    if (send_email(from, to, subject, body) < 0)
    {
        perror("send_email");
        return -1;
    }

    return 0;
}