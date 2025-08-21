//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

int main(int argc, char *argv[]) {
    SSL_CTX *ctx;
    SSL *ssl;
    int sock;
    struct sockaddr_in server;
    char *server_name = "smtp.gmail.com";
    char *helo_domain = "localhost";
    char *from_addr = "sender@gmail.com";
    char *to_addr = "recipient@gmail.com";
    char *subject = "Test SMTP Client";
    char *body = "Hello, World!";
    char buffer[1024];

    // Initialize SSL context and SSL object
    ctx = SSL_CTX_new(SSLv23_method());
    if (ctx == NULL) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }
    ssl = SSL_new(ctx);
    if (ssl == NULL) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    // Connect to SMTP server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }
    server.sin_family = AF_INET;
    server.sin_port = htons(465);
    inet_pton(AF_INET, server_name, &server.sin_addr);
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("connect");
        exit(1);
    }

    // Start SSL handshake
    if (SSL_connect(ssl)!= 1) {
        ERR_print_errors_fp(stderr);
        exit(1);
    }

    // Send HELO command
    snprintf(buffer, sizeof(buffer), "HELO %s\r\n", helo_domain);
    send(sock, buffer, strlen(buffer), 0);

    // Send MAIL FROM command
    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", from_addr);
    send(sock, buffer, strlen(buffer), 0);

    // Send RCPT TO command
    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", to_addr);
    send(sock, buffer, strlen(buffer), 0);

    // Send DATA command
    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    send(sock, buffer, strlen(buffer), 0);

    // Send message body
    snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
    send(sock, buffer, strlen(buffer), 0);

    // Close SSL connection
    SSL_shutdown(ssl);
    SSL_free(ssl);
    SSL_CTX_free(ctx);

    // Close socket
    close(sock);

    return 0;
}