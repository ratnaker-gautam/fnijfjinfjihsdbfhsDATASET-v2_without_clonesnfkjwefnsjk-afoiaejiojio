//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024
#define EMAIL_SIZE 256

void *send_email(void *arg);

typedef struct {
    char *smtp_server;
    char *from_email;
    char *to_email;
    char *subject;
    char *body;
} email_t;

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int smtp_connect(const char *smtp_server) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        error_handling("Socket creation failed");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    inet_pton(AF_INET, smtp_server, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Connection to SMTP server failed");
    }

    return sock;
}

void smtp_send_command(int sock, const char *command) {
    send(sock, command, strlen(command), 0);
    char buffer[BUFFER_SIZE];
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
}

void smtp_send_email(int sock, email_t *email) {
    char command[BUFFER_SIZE];

    sprintf(command, "EHLO localhost\r\n");
    smtp_send_command(sock, command);

    sprintf(command, "MAIL FROM:<%s>\r\n", email->from_email);
    smtp_send_command(sock, command);

    sprintf(command, "RCPT TO:<%s>\r\n", email->to_email);
    smtp_send_command(sock, command);

    sprintf(command, "DATA\r\n");
    smtp_send_command(sock, command);

    sprintf(command, "Subject: %s\r\n", email->subject);
    smtp_send_command(sock, command);
    snprintf(command, BUFFER_SIZE, "%s\r\n.\r\n", email->body);
    smtp_send_command(sock, command);

    smtp_send_command(sock, "QUIT\r\n");
}

void *send_email(void *arg) {
    email_t *email = (email_t *)arg;
    int sock = smtp_connect(email->smtp_server);
    smtp_send_email(sock, email);
    close(sock);
    return NULL;
}

int main() {
    pthread_t threads[5];
    email_t emails[5];

    for (int i = 0; i < 5; i++) {
        emails[i].smtp_server = "smtp.example.com"; // Change this to your SMTP server
        emails[i].from_email = "sender@example.com"; // Change as needed
        emails[i].to_email = "recipient@example.com"; // Change as needed
        emails[i].subject = "Test Email";
        emails[i].body = "This is a test email sent from a multi-threaded SMTP client in C.";

        if (pthread_create(&threads[i], NULL, send_email, (void *)&emails[i]) != 0) {
            error_handling("Failed to create thread");
        }
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All emails sent successfully.\n");
    return 0;
}