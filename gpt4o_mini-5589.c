//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 465
#define USERNAME "your_email@example.com"
#define PASSWORD "your_password"
#define FROM "your_email@example.com"
#define TO "recipient@example.com"
#define SUBJECT "Test Email"
#define BODY "Hello, this is a test email from the SMTP client."

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void init_openssl() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
}

void cleanup_openssl() {
    EVP_cleanup();
}

SSL_CTX *create_context() {
    SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) {
        handle_error("Unable to create SSL context");
    }
    return ctx;
}

void configure_context(SSL_CTX *ctx) {
    SSL_CTX_set_options(ctx, SSL_OP_NO_SSLv2);
}

void smtp_send(int sockfd, SSL *ssl) {
    char buffer[1024];

    snprintf(buffer, sizeof(buffer), "EHLO localhost\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    // Send username
    snprintf(buffer, sizeof(buffer), "%s\r\n", USERNAME);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    // Send password
    snprintf(buffer, sizeof(buffer), "%s\r\n", PASSWORD);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    // Send MAIL FROM
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", FROM);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    // Send RCPT TO
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", TO);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    // Send DATA
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    // Send email content
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", SUBJECT, BODY);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);

    // Quit
    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer) - 1);
    printf("Server: %s\n", buffer);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    SSL_CTX *ctx;
    SSL *ssl;

    // Initialize OpenSSL
    init_openssl();
    ctx = create_context();
    configure_context(ctx);

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    // Define server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with actual SMTP server IP

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to the server failed");
    }

    // Create SSL connection
    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sockfd);
    
    if (SSL_connect(ssl) <= 0) {
        handle_error("SSL connection failed");
    }

    smtp_send(sockfd, ssl);

    // Clean up
    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sockfd);
    SSL_CTX_free(ctx);
    cleanup_openssl();
    
    return 0;
}