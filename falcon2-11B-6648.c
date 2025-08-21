//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <openssl/ssl.h>

#define SERVER_IP "smtp.gmail.com"
#define SERVER_PORT 465
#define EMAIL_ADDR "sender@gmail.com"
#define EMAIL_PASS "your-password"

int main(int argc, char *argv[]) {
    // Connect to the SMTP server
    int sockfd, portno;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    portno = 465;

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);

    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("ERROR, cannot resolve server address");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Create a SSL context
    SSL_CTX *ssl_ctx;
    SSL *ssl;

    if ((ssl_ctx = SSL_CTX_new(SSLv23_client_method())) == NULL) {
        fprintf(stderr, "SSL_CTX_new failed\n");
        exit(1);
    }

    if ((ssl = SSL_new(ssl_ctx)) == NULL) {
        fprintf(stderr, "SSL_new failed\n");
        exit(1);
    }

    if (SSL_set_fd(ssl, sockfd) <= 0) {
        fprintf(stderr, "SSL_set_fd failed\n");
        exit(1);
    }

    if (SSL_connect(ssl) <= 0) {
        fprintf(stderr, "SSL_connect failed\n");
        exit(1);
    }

    // Send email
    if (SSL_write(ssl, "EHLO localhost\r\n", 11) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "MAIL FROM: <sender@gmail.com>\r\n", 26) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "RCPT TO: <receiver@gmail.com>\r\n", 25) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "DATA\r\n", 7) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "Subject: Test Email\r\n", 23) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "From: sender@gmail.com\r\n", 20) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "To: receiver@gmail.com\r\n", 20) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "This is a test email\r\n.\r\n", 29) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }
    if (SSL_write(ssl, "QUIT\r\n", 7) <= 0) {
        fprintf(stderr, "SSL_write failed\n");
        exit(1);
    }

    // Clean up
    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ssl_ctx);
    close(sockfd);

    return 0;
}