//GPT-4o-mini DATASET v1.0 Category: Building a SMTP Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define SMTP_PORT 465
#define BUFFER_SIZE 1024

void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

SSL_CTX* initSslContext() {
    SSL_METHOD *sslMethod;
    SSL_CTX *ctx;

    OpenSSL_add_all_algorithms(); 
    SSL_load_error_strings(); 
    sslMethod = SSLv23_client_method();
    ctx = SSL_CTX_new(sslMethod);

    if (!ctx) {
        ERR_print_errors_fp(stderr);
        handleError("Unable to create SSL context");
    }

    return ctx;
}

void sendEmail(SSL *ssl, const char *from, const char *to, const char *subject, const char *body) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, sizeof(buffer), "EHLO localhost\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    SSL_write(ssl, buffer, strlen(buffer));
    SSL_read(ssl, buffer, sizeof(buffer));
    printf("%s", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <smtp_server> <from_email> <to_email> <subject> <body>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *smtp_server = argv[1];
    const char *from_email = argv[2];
    const char *to_email = argv[3];
    const char *subject = argv[4];
    const char *body = argv[5];

    int sockfd;
    struct sockaddr_in server_addr;
    SSL_CTX *ctx;
    SSL *ssl;

    ctx = initSslContext();
    ssl = SSL_new(ctx);

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handleError("Socket creation failed");
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SMTP_PORT);
    if (inet_pton(AF_INET, smtp_server, &server_addr.sin_addr) <= 0) {
        handleError("Invalid address/ Address not supported");
    }

    // Connect to the SMTP server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handleError("Connection failed");
    }

    SSL_set_fd(ssl, sockfd);
    
    // Attempt to establish an SSL connection
    if (SSL_connect(ssl) <= 0) {
        ERR_print_errors_fp(stderr);
        handleError("SSL connection failed");
    }

    sendEmail(ssl, from_email, to_email, subject, body);

    // Clean up
    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(sockfd);
    SSL_CTX_free(ctx);
    EVP_cleanup();

    return EXIT_SUCCESS;
}