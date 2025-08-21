//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 587
#define BUF_SIZE 1024

void send_command(int sock, const char* cmd) {
    send(sock, cmd, strlen(cmd), 0);
}

void receive_response(int sock) {
    char buffer[BUF_SIZE];
    recv(sock, buffer, BUF_SIZE-1, 0);
    printf("%s", buffer);
}

void send_email(const char* from, const char* to, const char* subject, const char* body) {
    int sock;
    struct sockaddr_in server_addr;
    char buf[BUF_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, SMTP_SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Could not connect to server");
        exit(EXIT_FAILURE);
    }

    receive_response(sock); // Read server greeting

    // EHLO
    send_command(sock, "EHLO localhost\r\n");
    receive_response(sock);

    // AUTH LOGIN (pseudo-auth without credentials for simplicity)
    send_command(sock, "AUTH LOGIN\r\n");
    receive_response(sock);

    // MAIL FROM
    snprintf(buf, sizeof(buf), "MAIL FROM:<%s>\r\n", from);
    send_command(sock, buf);
    receive_response(sock);

    // RCPT TO
    snprintf(buf, sizeof(buf), "RCPT TO:<%s>\r\n", to);
    send_command(sock, buf);
    receive_response(sock);

    // DATA
    send_command(sock, "DATA\r\n");
    receive_response(sock);

    // Email headers and body
    snprintf(buf, sizeof(buf), "Subject: %s\r\nFrom: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, from, to, body);
    send_command(sock, buf);
    receive_response(sock);

    // QUIT
    send_command(sock, "QUIT\r\n");
    receive_response(sock);

    close(sock);
}

int main() {
    const char* from = "you@example.com";
    const char* to = "friend@example.com";
    const char* subject = "Greetings!";
    const char* body = "This is a test email sent from my C email client.";

    send_email(from, to, subject, body);
    return 0;
}