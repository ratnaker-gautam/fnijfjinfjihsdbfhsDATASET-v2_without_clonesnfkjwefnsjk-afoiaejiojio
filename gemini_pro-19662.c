//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 465

int main(int argc, char **argv)
{
    if (argc != 3) {
        printf("Usage: %s <server_ip> <sender_email>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize OpenSSL
    SSL_library_init();
    SSL_load_error_strings();

    // Create a SSL context
    SSL_CTX *ctx = SSL_CTX_new(SSLv23_client_method());
    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Load the CA certificate
    if (SSL_CTX_load_verify_locations(ctx, "ca.pem", NULL) != 1) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Connect to the server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Create a SSL object
    SSL *ssl = SSL_new(ctx);
    if (ssl == NULL) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Set the SSL socket
    SSL_set_fd(ssl, sockfd);

    // Perform the SSL handshake
    if (SSL_connect(ssl) != 1) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Send the sender email
    char buf[1024];
    sprintf(buf, "EHLO localhost\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }
    if (SSL_read(ssl, buf, sizeof(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    sprintf(buf, "MAIL FROM: <%s>\r\n", argv[2]);
    if (SSL_write(ssl, buf, strlen(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }
    if (SSL_read(ssl, buf, sizeof(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Send the recipient email
    sprintf(buf, "RCPT TO: <recipient@example.com>\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }
    if (SSL_read(ssl, buf, sizeof(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Send the email data
    sprintf(buf, "DATA\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }
    if (SSL_read(ssl, buf, sizeof(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    char *email_data = "Subject: Test Email\r\n\r\nThis is a test email sent using OpenSSL.";
    if (SSL_write(ssl, email_data, strlen(email_data)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }
    if (SSL_read(ssl, buf, sizeof(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Send the end of the email data
    sprintf(buf, ".\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }
    if (SSL_read(ssl, buf, sizeof(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Quit the server
    sprintf(buf, "QUIT\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }
    if (SSL_read(ssl, buf, sizeof(buf)) < 0) {
        ERR_print_errors_fp(stderr);
        return EXIT_FAILURE;
    }

    // Cleanup
    SSL_free(ssl);
    SSL_CTX_free(ctx);
    close(sockfd);
    return EXIT_SUCCESS;
}