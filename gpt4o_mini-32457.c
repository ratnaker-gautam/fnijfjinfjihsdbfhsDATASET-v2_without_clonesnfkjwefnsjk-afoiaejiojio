//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SERVER "smtp.example.com"
#define PORT 587
#define BUFFER_SIZE 1024

void die(const char *message) {
    perror(message);
    exit(1);
}

void send_command(int sockfd, SSL *ssl, const char *command, char *response) {
    SSL_write(ssl, command, strlen(command));
    SSL_write(ssl, "\r\n", 2);
    SSL_read(ssl, response, BUFFER_SIZE);
    printf("%s", response);
}

void send_email(const char *from, const char *to, const char *subject, const char *message) {
    int sockfd;
    struct sockaddr_in server_addr;
    SSL_CTX *ctx;
    SSL *ssl;
    char buffer[BUFFER_SIZE];

    // Initialize OpenSSL
    SSL_library_init();
    OpenSSL_add_all_algorithms();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(TLS_client_method());
    
    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        die("Unable to create socket");
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Change to SMTP server IP resolution

    // Connect to SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Connection failed");
    }

    // Start SSL connection
    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sockfd);
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        close(sockfd);
        SSL_free(ssl);
        SSL_CTX_free(ctx);
        exit(1);
    }

    // Read server greeting
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Send HELO command
    send_command(sockfd, ssl, "HELO localhost", buffer);
    
    // Send MAIL FROM command
    char mail_from[BUFFER_SIZE];
    snprintf(mail_from, sizeof(mail_from), "MAIL FROM:<%s>", from);
    send_command(sockfd, ssl, mail_from, buffer);
    
    // Send RCPT TO command
    char rcpt_to[BUFFER_SIZE];
    snprintf(rcpt_to, sizeof(rcpt_to), "RCPT TO:<%s>", to);
    send_command(sockfd, ssl, rcpt_to, buffer);
    
    // Send DATA command
    send_command(sockfd, ssl, "DATA", buffer);
    
    // Send email headers and message
    SSL_write(ssl, "Subject: ", 9);
    SSL_write(ssl, subject, strlen(subject));
    SSL_write(ssl, "\r\n", 2);
    SSL_write(ssl, "From: ", 6);
    SSL_write(ssl, from, strlen(from));
    SSL_write(ssl, "\r\n", 2);
    SSL_write(ssl, "To: ", 4);
    SSL_write(ssl, to, strlen(to));
    SSL_write(ssl, "\r\n", 2);
    SSL_write(ssl, "\r\n", 2);
    
    SSL_write(ssl, message, strlen(message));
    SSL_write(ssl, "\r\n.", 3); // End of data signal
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);
    
    // Send QUIT command
    send_command(sockfd, ssl, "QUIT", buffer);
    
    // Clean up
    close(sockfd);
    SSL_free(ssl);
    SSL_CTX_free(ctx);
}

int main() {
    char from[100], to[100], subject[100], message[500];

    printf("Enter your email (from): ");
    fgets(from, sizeof(from), stdin);
    strtok(from, "\n"); // Remove newline
    
    printf("Enter recipient email (to): ");
    fgets(to, sizeof(to), stdin);
    strtok(to, "\n");

    printf("Enter subject: ");
    fgets(subject, sizeof(subject), stdin);
    strtok(subject, "\n");

    printf("Enter your message:\n");
    fgets(message, sizeof(message), stdin);
    strtok(message, "\n"); // Remove newline

    send_email(from, to, subject, message);
    return 0;
}