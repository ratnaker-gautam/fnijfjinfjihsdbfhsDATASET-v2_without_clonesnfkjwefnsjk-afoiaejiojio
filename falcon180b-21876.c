//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define PORT 25
#define MAX_LINE 1024
#define BUFFER_SIZE 4096

int main(int argc, char **argv) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[BUFFER_SIZE];
    char line[MAX_LINE];
    char *token;
    time_t t;
    FILE *fp;
    char *subject = "Testing SMTP Client";
    char *from = "sender@example.com";
    char *to = "recipient@example.com";
    char *message = "Hello, this is a test message! ";

    printf("Starting SMTP client...\n");

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "smtp.example.com", &servaddr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send HELO command
    send(sockfd, "HELO client.example.com\r\n", strlen("HELO client.example.com\r\n"), 0);

    // Send MAIL FROM command
    sprintf(line, "MAIL FROM: <%s>\r\n", from);
    send(sockfd, line, strlen(line), 0);

    // Send RCPT TO command
    sprintf(line, "RCPT TO: <%s>\r\n", to);
    send(sockfd, line, strlen(line), 0);

    // Send DATA command
    send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);

    // Send message content
    sprintf(line, "Subject: %s\r\n", subject);
    send(sockfd, line, strlen(line), 0);
    sprintf(line, "Date: %s\r\n", ctime(&t));
    send(sockfd, line, strlen(line), 0);
    sprintf(line, "From: %s\r\n", from);
    send(sockfd, line, strlen(line), 0);
    sprintf(line, "To: %s\r\n", to);
    send(sockfd, line, strlen(line), 0);
    send(sockfd, "Message-ID: <1234567890@client.example.com>\r\n", strlen("Message-ID: <1234567890@client.example.com>\r\n"), 0);
    send(sockfd, "Content-Type: text/plain\r\n", strlen("Content-Type: text/plain\r\n"), 0);
    send(sockfd, "\r\n", 2, 0);
    send(sockfd, message, strlen(message), 0);
    send(sockfd, "\r\n", 2, 0);

    // Send QUIT command
    send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);

    // Close socket
    close(sockfd);

    printf("SMTP client finished.\n");

    return 0;
}