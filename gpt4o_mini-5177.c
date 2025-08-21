//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define MAX_BUFFER_SIZE 1024
#define SMTP_SERVER "smtp.example.com"
#define SMTP_PORT 465 // Typically used for SSL

void handleError(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

SSL_CTX *createContext() {
    SSL_CTX *ctx;

    ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) {
        ERR_print_errors_fp(stderr);
        abort();
    }
    return ctx;
}

void configureContext(SSL_CTX *ctx) {
    SSL_CTX_set_options(ctx, SSL_OP_NO_SSLv2);
}

int createSocket(const char *hostname, int port) {
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        handleError("Unable to create socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        handleError("Invalid address/ Address not supported");
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handleError("Connection failed");
    }
    
    return sock;
}

void sendEmail(SSL *ssl, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[MAX_BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "EHLO %s\r\n", from);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    // Base64 encoding username and password would be required here (omit for simplicity)
    snprintf(buffer, sizeof(buffer), "USER base64_encoded_username\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "PASS base64_encoded_password\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
}

int main() {
    SSL_CTX *ctx;
    SSL *ssl;

    ctx = createContext();
    configureContext(ctx);

    int sock = createSocket(SMTP_SERVER, SMTP_PORT);
    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);

    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        close(sock);
        SSL_CTX_free(ctx);
        exit(EXIT_FAILURE);
    }

    const char *from = "your_email@example.com";
    const char *to = "recipient@example.com";
    const char *subject = "Test Email";
    const char *body = "Hello, this is a test email sent from a C program using SSL.";

    sendEmail(ssl, from, to, subject, body);

    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sock);
    SSL_CTX_free(ctx);

    printf("Email sent successfully!\n");
    return 0;
}