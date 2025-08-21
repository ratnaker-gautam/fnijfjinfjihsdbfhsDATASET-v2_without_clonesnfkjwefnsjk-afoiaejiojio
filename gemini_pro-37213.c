//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return 1;
    }

    // Set up the socket address structure
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(25);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the SMTP server
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("connect");
        return 1;
    }

    // Get the greeting message from the server
    char buf[1024];
    if (recv(sock, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        return 1;
    }

    // Send the HELO command
    if (send(sock, "HELO localhost\r\n", strlen("HELO localhost\r\n"), 0) < 0)
    {
        perror("send");
        return 1;
    }

    // Get the response from the server
    if (recv(sock, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        return 1;
    }

    // Send the MAIL FROM command
    if (send(sock, "MAIL FROM: <sender@example.com>\r\n", strlen("MAIL FROM: <sender@example.com>\r\n"), 0) < 0)
    {
        perror("send");
        return 1;
    }

    // Get the response from the server
    if (recv(sock, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        return 1;
    }

    // Send the RCPT TO command
    if (send(sock, "RCPT TO: <recipient@example.com>\r\n", strlen("RCPT TO: <recipient@example.com>\r\n"), 0) < 0)
    {
        perror("send");
        return 1;
    }

    // Get the response from the server
    if (recv(sock, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        return 1;
    }

    // Send the DATA command
    if (send(sock, "DATA\r\n", strlen("DATA\r\n"), 0) < 0)
    {
        perror("send");
        return 1;
    }

    // Get the response from the server
    if (recv(sock, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        return 1;
    }

    // Send the email message
    if (send(sock, "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n", strlen("Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n"), 0) < 0)
    {
        perror("send");
        return 1;
    }

    // Get the response from the server
    if (recv(sock, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        return 1;
    }

    // Send the QUIT command
    if (send(sock, "QUIT\r\n", strlen("QUIT\r\n"), 0) < 0)
    {
        perror("send");
        return 1;
    }

    // Get the response from the server
    if (recv(sock, buf, sizeof(buf), 0) < 0)
    {
        perror("recv");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}