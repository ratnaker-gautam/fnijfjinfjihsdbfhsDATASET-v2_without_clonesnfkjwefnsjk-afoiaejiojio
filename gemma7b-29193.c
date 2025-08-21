//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

void send_email(char *smtp_server, char *smtp_port, char *sender, char *recipient, char *subject, char *message)
{
    int sockfd, conned, i, len, blen;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(587));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(atoi(smtp_port));
    serv_addr.sin_addr.s_addr = inet_addr(smtp_server);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    conned = 1;

    // Send HELO command
    sprintf(buffer, "HELO %s\r\n", sender);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM %s\r\n", sender);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO %s\r\n", recipient);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Send email message
    send(sockfd, message, strlen(message), 0);

    // Send QUIT command
    sprintf(buffer, "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    close(sockfd);
}

int main()
{
    char *smtp_server = "localhost";
    char *smtp_port = "25";
    char *sender = "sender@example.com";
    char *recipient = "recipient@example.com";
    char *subject = "Test email";
    char *message = "This is a test email message.";

    send_email(smtp_server, smtp_port, sender, recipient, subject, message);

    return 0;
}