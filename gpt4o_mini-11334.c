//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SMTP_PORT 587
#define BUFFER_SIZE 1024

// Function to print error messages
void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

// Function to initialize OpenSSL
void initOpenSSL() {
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
}

// Function to create a secure connection
SSL *createSecureConnection(const char *hostname) {
    SSL_CTX *ctx;
    SSL *ssl;

    ctx = SSL_CTX_new(TLS_client_method());
    if (!ctx) {
        handleError("Unable to create SSL context");
    }

    ssl = SSL_new(ctx);
    if (!ssl) {
        handleError("Unable to create SSL structure");
    }

    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handleError("Unable to create socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        handleError("Invalid address/Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handleError("Connection Failed");
    }

    SSL_set_fd(ssl, sockfd);
    if (SSL_connect(ssl) <= 0) {
        handleError("SSL Connect failed");
    }

    return ssl;
}

// Function to send a message
void sendEmail(SSL *ssl, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];

    snprintf(buffer, sizeof(buffer), "EHLO example.com\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "%s\r\n", "Base64EncodedUsername");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));

    snprintf(buffer, sizeof(buffer), "%s\r\n", "Base64EncodedPassword");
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
    SSL_read(ssl, buffer, sizeof(buffer));
}

// Main function to run the email client
int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s <hostname> <from_email> <to_email> <subject> <message>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *hostname = argv[1];
    const char *from = argv[2];
    const char *to = argv[3];
    const char *subject = argv[4];
    const char *body = argv[5];

    initOpenSSL();
    SSL *ssl = createSecureConnection(hostname);

    sendEmail(ssl, from, to, subject, body);

    SSL_shutdown(ssl);
    SSL_free(ssl);
    return EXIT_SUCCESS;
}