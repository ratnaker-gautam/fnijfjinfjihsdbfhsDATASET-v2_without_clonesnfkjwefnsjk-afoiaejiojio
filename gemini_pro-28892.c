//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024

int main() {
    // What the heck is an SMTP server? Let's find out!
    const char *smtp_server = "smtp.example.com";
    int smtp_port = 25;

    // Hey, we're gonna need a socket!
    int sockfd;
    struct sockaddr_in servaddr;

    // First, let's create the socket.
    // This is like building a brand new mailbox!
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Now, let's set up the server address.
    // We're sending our mail to this address!
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(smtp_port);
    if (inet_pton(AF_INET, smtp_server, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    // Okay, time to connect to the server!
    // It's like dialing the number on a mailbox.
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    // Hello there, SMTP server! Who's this?
    char line[MAX_LINE];
    memset(line, 0, sizeof(line));
    if (read(sockfd, line, MAX_LINE - 1) <= 0) {
        perror("read");
        return 1;
    }
    printf("Server: %s", line);

    // It's me, the email client! Let's start chatting!
    char cmd[MAX_LINE];
    while (1) {
        // What do you want me to do now, server?
        memset(cmd, 0, sizeof(cmd));
        if (read(sockfd, cmd, MAX_LINE - 1) <= 0) {
            perror("read");
            return 1;
        }
        printf("Server: %s", cmd);

        // Okay, I'll do that!
        if (strncmp(cmd, "QUIT", 4) == 0) {
            // Time to say goodbye.
            memset(line, 0, sizeof(line));
            strcpy(line, "QUIT\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }
            break;
        } else if (strncmp(cmd, "MAIL FROM", 9) == 0) {
            // I'm sending an email from this address!
            memset(line, 0, sizeof(line));
            strcpy(line, "MAIL FROM: <sender@example.com>\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }
        } else if (strncmp(cmd, "RCPT TO", 7) == 0) {
            // I'm sending an email to this address!
            memset(line, 0, sizeof(line));
            strcpy(line, "RCPT TO: <recipient@example.com>\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }
        } else if (strncmp(cmd, "DATA", 4) == 0) {
            // Here's the email!
            memset(line, 0, sizeof(line));
            strcpy(line, "DATA\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }

            // Okay, server, here's what I'm sending:
            // From: sender@example.com
            // To: recipient@example.com
            // Subject: This is an email!

            memset(line, 0, sizeof(line));
            strcpy(line, "From: sender@example.com\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }

            memset(line, 0, sizeof(line));
            strcpy(line, "To: recipient@example.com\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }

            memset(line, 0, sizeof(line));
            strcpy(line, "Subject: This is an email!\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }

            // And here's the email body:

            memset(line, 0, sizeof(line));
            strcpy(line, "This is an email from the email client. I hope you're having a great day!\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }

            // Okay, that's it!
            memset(line, 0, sizeof(line));
            strcpy(line, ".\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }
        } else {
            // I don't know what you're asking me to do!
            memset(line, 0, sizeof(line));
            strcpy(line, "I don't understand. Please try again.\r\n");
            if (write(sockfd, line, strlen(line)) <= 0) {
                perror("write");
                return 1;
            }
        }
    }

    // That's all, folks! We sent the email!
    // Now, let's close the connection and go home.
    close(sockfd);
    return 0;
}