//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: active
/*
 * Building an SMTP Client example program in an active style.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 1024
#define PORT 25

int main()
{
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("smtp.example.com");
    server.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("connect failed");
        exit(1);
    }

    // Send the EHLO command
    char buffer[BUFSIZE];
    snprintf(buffer, BUFSIZE, "EHLO %s\r\n", "example.com");
    if (send(sock, buffer, strlen(buffer), 0) < 0)
    {
        perror("send failed");
        exit(1);
    }

    // Receive the response
    if (recv(sock, buffer, BUFSIZE, 0) < 0)
    {
        perror("recv failed");
        exit(1);
    }

    // Print the response
    printf("Response: %s\n", buffer);

    // Send the MAIL FROM command
    snprintf(buffer, BUFSIZE, "MAIL FROM: %s\r\n", "sender@example.com");
    if (send(sock, buffer, strlen(buffer), 0) < 0)
    {
        perror("send failed");
        exit(1);
    }

    // Receive the response
    if (recv(sock, buffer, BUFSIZE, 0) < 0)
    {
        perror("recv failed");
        exit(1);
    }

    // Print the response
    printf("Response: %s\n", buffer);

    // Send the RCPT TO command
    snprintf(buffer, BUFSIZE, "RCPT TO: %s\r\n", "recipient@example.com");
    if (send(sock, buffer, strlen(buffer), 0) < 0)
    {
        perror("send failed");
        exit(1);
    }

    // Receive the response
    if (recv(sock, buffer, BUFSIZE, 0) < 0)
    {
        perror("recv failed");
        exit(1);
    }

    // Print the response
    printf("Response: %s\n", buffer);

    // Send the DATA command
    snprintf(buffer, BUFSIZE, "DATA\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0)
    {
        perror("send failed");
        exit(1);
    }

    // Receive the response
    if (recv(sock, buffer, BUFSIZE, 0) < 0)
    {
        perror("recv failed");
        exit(1);
    }

    // Print the response
    printf("Response: %s\n", buffer);

    // Send the message
    char message[BUFSIZE];
    snprintf(message, BUFSIZE, "Subject: Hello from C!\r\n\r\nThis is a test message sent from C.\r\n");
    if (send(sock, message, strlen(message), 0) < 0)
    {
        perror("send failed");
        exit(1);
    }

    // Receive the response
    if (recv(sock, buffer, BUFSIZE, 0) < 0)
    {
        perror("recv failed");
        exit(1);
    }

    // Print the response
    printf("Response: %s\n", buffer);

    // Send the QUIT command
    snprintf(buffer, BUFSIZE, "QUIT\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0)
    {
        perror("send failed");
        exit(1);
    }

    // Receive the response
    if (recv(sock, buffer, BUFSIZE, 0) < 0)
    {
        perror("recv failed");
        exit(1);
    }

    // Print the response
    printf("Response: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}