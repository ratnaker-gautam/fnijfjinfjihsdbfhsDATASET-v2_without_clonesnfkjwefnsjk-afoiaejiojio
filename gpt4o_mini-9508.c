//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void check_response(int sock, const char *expected) {
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);

    if (strncmp(buffer, expected, 3) != 0) {
        fprintf(stderr, "Unexpected response from server: %s\n", buffer);
        exit(EXIT_FAILURE);
    }
}

void send_command(int sock, const char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    printf("Sending: %s", cmd);
    check_response(sock, "220");
}

void smtp_auth(int sock, const char *username, const char *password) {
    char command[BUFFER_SIZE];

    // EHLO
    send_command(sock, "EHLO client.example.com\r\n");

    // AUTH LOGIN
    send_command(sock, "AUTH LOGIN\r\n");

    // Sending username in base64
    snprintf(command, sizeof(command), "%s\r\n", "dXNlcm5hbWU=\r\n"); // base64 for "username"
    send(sock, command, strlen(command), 0);
    check_response(sock, "334");

    // Sending password in base64
    snprintf(command, sizeof(command), "%s\r\n", "cGFzc3dvcmQ=\r\n"); // base64 for "password"
    send(sock, command, strlen(command), 0);
    check_response(sock, "235");
}

void send_email(int sock, const char *from, const char *to, const char *subject, const char *body) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "MAIL FROM: <%s>\r\n", from);
    send(sock, command, strlen(command), 0);
    check_response(sock, "250");

    snprintf(command, sizeof(command), "RCPT TO: <%s>\r\n", to);
    send(sock, command, strlen(command), 0);
    check_response(sock, "250");

    send(sock, "DATA\r\n", 6, 0);
    check_response(sock, "354");

    // Start email body
    snprintf(command, sizeof(command), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sock, command, strlen(command), 0);
    check_response(sock, "250");
}

int main() {
    const char *smtp_server = "smtp.example.com";
    const char *username = "username"; // replace with actual username
    const char *password = "password"; // replace with actual password
    const char *from = "from@example.com";
    const char *to = "to@example.com";
    const char *subject = "Test Email from SMTP Client";
    const char *body = "Hello, this is a test email sent from a custom SMTP client in C!";

    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1"); // Replace with actual SMTP server IP

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(sock);
        return EXIT_FAILURE;
    }

    // Authenticate and send mail
    smtp_auth(sock, username, password);
    send_email(sock, from, to, subject, body);

    // Close connection
    send(sock, "QUIT\r\n", 6, 0);
    check_response(sock, "221");
    close(sock);

    printf("Email sent successfully!\n");
    return EXIT_SUCCESS;
}