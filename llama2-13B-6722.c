//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_EMAIL_LENGTH 512
#define MAX_USERNAME_LENGTH 64
#define MAX_PASSWORD_LENGTH 64

struct email_message {
    char *subject;
    char *body;
    char *from;
    char *to;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    char *username = "invasive_username";
    char *password = "invasive_password";

    // Send login command
    char login_command[1024];
    sprintf(login_command, "LOGIN %s %s", username, password);
    send(sock, login_command, strlen(login_command), 0);

    // Read response
    char response[1024];
    recv(sock, response, 1024, 0);

    // Parse response
    char *token = strtok(response, " ");
    if (token == NULL || strcmp(token, "250") != 0) {
        fprintf(stderr, "Login failed: %s\n", response);
        exit(1);
    }

    // Send MAIL FROM command
    char mail_from_command[1024];
    sprintf(mail_from_command, "MAIL FROM:<%s@example.com>", username);
    send(sock, mail_from_command, strlen(mail_from_command), 0);

    // Read response
    recv(sock, response, 1024, 0);

    // Parse response
    token = strtok(response, " ");
    if (token == NULL || strcmp(token, "250") != 0) {
        fprintf(stderr, "MAIL FROM failed: %s\n", response);
        exit(1);
    }

    // Send RCPT TO command
    char rcpt_to_command[1024];
    sprintf(rcpt_to_command, "RCPT TO:<%s@example.com>", username);
    send(sock, rcpt_to_command, strlen(rcpt_to_command), 0);

    // Read response
    recv(sock, response, 1024, 0);

    // Parse response
    token = strtok(response, " ");
    if (token == NULL || strcmp(token, "250") != 0) {
        fprintf(stderr, "RCPT TO failed: %s\n", response);
        exit(1);
    }

    // Send DATA command
    char data_command[1024];
    sprintf(data_command, "DATA\r\n.");
    send(sock, data_command, strlen(data_command), 0);

    // Read response
    recv(sock, response, 1024, 0);

    // Parse response
    token = strtok(response, " ");
    if (token == NULL || strcmp(token, "354") != 0) {
        fprintf(stderr, "DATA failed: %s\n", response);
        exit(1);
    }

    // Send email body
    char body[1024];
    sprintf(body, "Hello, this is an invasive email client!");
    send(sock, body, strlen(body), 0);

    // Read response
    recv(sock, response, 1024, 0);

    // Parse response
    token = strtok(response, " ");
    if (token == NULL || strcmp(token, "250") != 0) {
        fprintf(stderr, "DATA failed: %s\n", response);
        exit(1);
    }

    // Send QUIT command
    char quit_command[1024];
    sprintf(quit_command, "QUIT\r\n.");
    send(sock, quit_command, strlen(quit_command), 0);

    // Read response
    recv(sock, response, 1024, 0);

    // Parse response
    token = strtok(response, " ");
    if (token == NULL || strcmp(token, "246") != 0) {
        fprintf(stderr, "QUIT failed: %s\n", response);
        exit(1);
    }

    close(sock);
    return 0;
}