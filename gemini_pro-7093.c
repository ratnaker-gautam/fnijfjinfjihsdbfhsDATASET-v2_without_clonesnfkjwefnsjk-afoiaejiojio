//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>

#define PORT 465
#define HOST "smtp.example.com"

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    SSL *ssl;
    SSL_CTX *ctx;
    char buf[1024];

    // Initialize OpenSSL
    SSL_library_init();
    SSL_load_error_strings();
    ctx = SSL_CTX_new(TLSv1_2_client_method());
    if (ctx == NULL) {
        perror("SSL_CTX_new");
        exit(1);
    }

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_aton(HOST, &servaddr.sin_addr) == 0) {
        perror("inet_aton");
        exit(1);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Create an SSL object
    ssl = SSL_new(ctx);
    if (ssl == NULL) {
        perror("SSL_new");
        exit(1);
    }

    // Set the socket to use the SSL object
    SSL_set_fd(ssl, sockfd);

    // Perform the SSL handshake
    if (SSL_connect(ssl) == -1) {
        perror("SSL_connect");
        exit(1);
    }

    // Send the HELO command
    snprintf(buf, sizeof(buf), "HELO localhost\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) == -1) {
        perror("SSL_write");
        exit(1);
    }

    // Get the response
    if (SSL_read(ssl, buf, sizeof(buf)) == -1) {
        perror("SSL_read");
        exit(1);
    }
    printf("Server response: %s", buf);

    // Send the MAIL FROM command
    snprintf(buf, sizeof(buf), "MAIL FROM: <you@example.com>\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) == -1) {
        perror("SSL_write");
        exit(1);
    }

    // Get the response
    if (SSL_read(ssl, buf, sizeof(buf)) == -1) {
        perror("SSL_read");
        exit(1);
    }
    printf("Server response: %s", buf);

    // Send the RCPT TO command
    snprintf(buf, sizeof(buf), "RCPT TO: <recipient@example.com>\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) == -1) {
        perror("SSL_write");
        exit(1);
    }

    // Get the response
    if (SSL_read(ssl, buf, sizeof(buf)) == -1) {
        perror("SSL_read");
        exit(1);
    }
    printf("Server response: %s", buf);

    // Send the DATA command
    snprintf(buf, sizeof(buf), "DATA\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) == -1) {
        perror("SSL_write");
        exit(1);
    }

    // Get the response
    if (SSL_read(ssl, buf, sizeof(buf)) == -1) {
        perror("SSL_read");
        exit(1);
    }
    printf("Server response: %s", buf);

    // Send the email body
    snprintf(buf, sizeof(buf), "Subject: This is a test email\r\n\r\nThis is the body of the email.\r\n.\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) == -1) {
        perror("SSL_write");
        exit(1);
    }

    // Get the response
    if (SSL_read(ssl, buf, sizeof(buf)) == -1) {
        perror("SSL_read");
        exit(1);
    }
    printf("Server response: %s", buf);

    // Send the QUIT command
    snprintf(buf, sizeof(buf), "QUIT\r\n");
    if (SSL_write(ssl, buf, strlen(buf)) == -1) {
        perror("SSL_write");
        exit(1);
    }

    // Close the connection
    SSL_free(ssl);
    close(sockfd);

    // Cleanup OpenSSL
    SSL_CTX_free(ctx);
    EVP_cleanup();

    return 0;
}