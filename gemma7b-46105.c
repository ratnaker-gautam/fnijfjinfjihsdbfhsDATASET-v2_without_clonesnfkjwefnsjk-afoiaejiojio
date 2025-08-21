//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

void send_mail(char *smtp_server, char *smtp_port, char *from_addr, char *to_addr, char *subject, char *message)
{
    int sockfd, newsockfd, port;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];

    port = atoi(smtp_port);
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr(smtp_server);

    connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    sprintf(buffer, "EHLO %s\r\n", from_addr);
    write(sockfd, buffer, strlen(buffer));

    sprintf(buffer, "MAIL FROM: %s\r\n", from_addr);
    write(sockfd, buffer, strlen(buffer));

    sprintf(buffer, "RCPT TO: %s\r\n", to_addr);
    write(sockfd, buffer, strlen(buffer));

    sprintf(buffer, "DATA\r\n");
    write(sockfd, buffer, strlen(buffer));

    write(sockfd, message, strlen(message));

    sprintf(buffer, "\r\n. \r\n");
    write(sockfd, buffer, strlen(buffer));

    close(sockfd);
}

int main()
{
    send_mail("smtp.gmail.com", "587", "sender@gmail.com", "recipient@gmail.com", "Subject: Test email", "This is a test email.");

    return 0;
}