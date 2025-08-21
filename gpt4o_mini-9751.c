//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SMTP_PORT 465
#define BUFFER_SIZE 1024

void initialize_openssl() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
}

void cleanup_openssl() {
    EVP_cleanup();
}

SSL_CTX *create_context() {
    SSL_CTX *ctx;
    ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) {
        perror("Unable to create SSL context");
        exit(EXIT_FAILURE);
    }
    return ctx;
}

void configure_context(SSL_CTX *ctx) {
    SSL_CTX_set_options(ctx, SSL_OP_NO_SSLv2);
}

void send_command(SSL *ssl, const char *cmd) {
    SSL_write(ssl, cmd, strlen(cmd));
    char buffer[BUFFER_SIZE] = {0};
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("%s", buffer);
}

int main() {
    initialize_openssl();
    SSL_CTX *ctx = create_context();
    configure_context(ctx);

    const char *smtp_server = "smtp.example.com"; // Change to your SMTP server
    const char *username = "your_email@example.com"; // Your email
    const char *password = "your_password"; // Your password
    const char *to_email = "recipient@example.com"; // Recipient's email
    const char *subject = "Hello from SMTP Client";
    const char *body = "This is a test email sent from a simple SMTP client in C!";

    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.0.2.0"); // Convert your server IP here

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to the server failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sock);
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        close(sock);
        SSL_free(ssl);
        SSL_CTX_free(ctx);
        cleanup_openssl();
        exit(EXIT_FAILURE);
    }

    // SMTP commands
    send_command(ssl, "EHLO localhost\r\n");
    send_command(ssl, "AUTH LOGIN\r\n");
    send_command(ssl, "dXNlcm5hbWU=\r\n"); // Base64 encoded username
    send_command(ssl, "cGFzc3dvcmQ=\r\n"); // Base64 encoded password
    send_command(ssl, "MAIL FROM: <your_email@example.com>\r\n");
    send_command(ssl, "RCPT TO: <recipient@example.com>\r\n");
    send_command(ssl, "DATA\r\n");
    
    char message[BUFFER_SIZE];
    snprintf(message, sizeof(message), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send_command(ssl, message);
    send_command(ssl, "QUIT\r\n");

    SSL_free(ssl);
    close(sock);
    SSL_CTX_free(ctx);
    cleanup_openssl();

    printf("Email sent successfully!\n");
    return 0;
}