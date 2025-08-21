//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *cmd, const char *response_prefix) {
    char buffer[1024];
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    
    if (strncmp(buffer, response_prefix, strlen(response_prefix)) != 0) {
        printf("Error: %s", buffer);
        exit(1);
    }
}

void send_email(const char *smtp_server, const char *from, const char *to, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);
    
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) 
        error("ERROR connecting");

    char buffer[1024];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Server response: %s", buffer);  

    send_command(sockfd, "HELO localhost\r\n", "250");
    
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    send_command(sockfd, buffer, "250");

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    send_command(sockfd, buffer, "250");

    send_command(sockfd, "DATA\r\n", "354");

    snprintf(buffer, sizeof(buffer), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send(sockfd, buffer, strlen(buffer), 0);

    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("Server response: %s", buffer);

    send_command(sockfd, "QUIT\r\n", "221");
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 6) {
        printf("Usage: %s <smtp_server> <from> <to> <subject> <body>\n", argv[0]);
        exit(1);
    }

    const char *smtp_server = argv[1];
    const char *from = argv[2];
    const char *to = argv[3];
    const char *subject = argv[4];
    const char *body = argv[5];

    send_email(smtp_server, from, to, subject, body);

    return 0;
}