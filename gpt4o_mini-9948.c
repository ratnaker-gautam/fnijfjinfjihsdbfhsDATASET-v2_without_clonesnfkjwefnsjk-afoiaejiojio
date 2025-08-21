//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function prototypes
void smtp_send(const char *smtp_server, const char *from_email, const char *to_email, const char *subject, const char *body);
void init_openssl();
SSL_CTX *create_context();
void configure_context(SSL_CTX *ctx);
void cleanup_openssl();

int main() {
    const char *smtp_server = "smtp.example.com"; // Change this to your SMTP server
    const char *from_email = "you@example.com"; // Your email
    const char *to_email = "recipient@example.com"; // Recipient's email
    const char *subject = "Test Email from SMTP Client";
    const char *body = "This is a test email sent from a C SMTP client.";

    smtp_send(smtp_server, from_email, to_email, subject, body);
    return 0;
}

void smtp_send(const char *smtp_server, const char *from_email, const char *to_email, const char *subject, const char *body) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    SSL_CTX *ctx;
    SSL *ssl;

    // Initialize OpenSSL
    init_openssl();
    ctx = create_context();
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("Cannot create socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0)
        error("Invalid address / Address not supported");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("Connection to SMTP server failed");

    // Establish an SSL connection
    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, sockfd);
    if (SSL_connect(ssl) <= 0)
        error("SSL connect failed");

    // Read SMTP server's response
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // EHLO command
    sprintf(buffer, "EHLO localhost\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // AUTH LOGIN command
    sprintf(buffer, "AUTH LOGIN\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Send base64 encoded username and password
    // Note: In a real-world application, you must base64 encode your credentials
    const char *username = "your_base64_encoded_username"; // Replace with base64 of your username
    const char *password = "your_base64_encoded_password"; // Replace with base64 of your password

    sprintf(buffer, "%s\r\n", username);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    sprintf(buffer, "%s\r\n", password);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", from_email);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", to_email);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // DATA command
    sprintf(buffer, "DATA\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Email headers and body
    sprintf(buffer, "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n%s\r\n.\r\n", from_email, to_email, subject, body);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // QUIT command
    sprintf(buffer, "QUIT\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, BUFFER_SIZE);
    printf("%s", buffer);

    // Clean up
    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sockfd);
    SSL_CTX_free(ctx);
    cleanup_openssl();
}

// Initialize OpenSSL
void init_openssl() {
    SSL_load_error_strings();
    SSL_library_init();
}

// Create SSL context
SSL_CTX *create_context() {
    const SSL_METHOD *method;
    SSL_CTX *ctx;

    method = SSLv23_client_method(); // Use TLS v1.2 and v1.3
    ctx = SSL_CTX_new(method);
    if (!ctx) error("Unable to create SSL context");
    return ctx;
}

// Clean up OpenSSL
void cleanup_openssl() {
    ERR_free_strings();
}